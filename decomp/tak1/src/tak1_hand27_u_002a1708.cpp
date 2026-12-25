#include "ps2_types.h"
#include "ps2_new.h"
#include "ps2_vu0_mmi.h"

typedef struct { s32 state; s32 flags; u8 pad08[0xbc]; } Shadow;
typedef struct { s32 state; s32 flags; u8 pad08[0x128]; } Emitter;
/* A growing array of pointers. */
struct PtrList {
    s32 items, count, capacity;
    s32 grow;
    u8 clear;               /* 0x10: zero the new room when growing */
    u8 sorted;              /* 0x11 */
    u8 pad12[2];

    PtrList(s32 growth) {
        items = 0;
        count = 0;
        capacity = 0;
        grow = growth;
        clear = 0;
        sorted = 0;
    }
};
typedef struct { s32 first; s32 pad04[3]; } NodeList;
typedef struct { s32 word[3]; } Chain;

typedef struct {
    s32 shadow_count;       /* 0x000 */
    s32 emitter_count;
    s32 trail_count;
    s32 shadows;            /* 0x00c */
    NodeList free_shadows;  /* 0x010 */
    NodeList active[3];     /* 0x020: one list per layer */
    NodeList fading[3];     /* 0x050 */
    u8 pad080[0x3c];
    s32 emitters;           /* 0x0bc */
    Chain free_emitters;    /* 0x0c0 */
    Chain used_emitters;    /* 0x0cc */
    s32 trails;             /* 0x0d8 */
    Chain free_trails;      /* 0x0dc */
    Chain used_trails;      /* 0x0e8 */
    s32 draw_list;          /* 0x0f4 */
    u8 pad0f8[0x1c];
    s32 layer_on[3];        /* 0x114 */
    s32 unk120[3];
    u8 pad12c[4];
    u8 unk130;
    u8 pad131;
    u16 unk132;
    u8 enabled;             /* 0x134 */
    u8 unk135;
    u8 paused;              /* 0x136 */
    u8 pad137;
    s32 lists[5];           /* 0x138: arrays sorted by name */
    s32 steps[5];           /* 0x14c: where a search of each starts */
    u8 pad160[0xc0];
} ShadowManager;

extern "C" {
extern u8 av1_g_00440d10[];
extern s32 av1_g_004413c0[];
extern s32 av1_fn_0021ca78(s32 size, s32 align, s32 heap);
extern void av1_fn_002175c8(void *list, s32 next, s32 previous);
extern void av1_fn_00217620(void *list, s32 items, s32 count, s32 size);
extern void av1_fn_0021f030(void *chain, s32 next);
extern void av1_fn_0021f078(void *chain, s32 items, s32 count, s32 size);
extern void *av1_fn_00380e38(void *to, s32 value, u32 size);
}

#define MANAGER ((ShadowManager *)(void *)av1_g_00440d10)

/* Every search starts at the beginning. */
static __inline__ void steps_clear(ShadowManager *self) {
    self->steps[0] = 0;
    self->steps[1] = 0;
    self->steps[2] = 0;
    self->steps[3] = 0;
    self->steps[4] = 0;
}

/* Sets up the shadow system with room for some shadows, emitters and trails. */
extern "C" s32 func_002A1708(s32 shadows, s32 emitters, s32 trails) {
    s32 i;
    s32 k;
    s32 layer;
    Shadow *shadow;
    Emitter *emitter;

    av1_fn_00380e38(MANAGER, 0, sizeof(ShadowManager));
    for (k = 4; k >= 0; k--) {
        av1_g_004413c0[k] = 0;
    }
    for (i = 0; i < 3; i++) {
        MANAGER->layer_on[i] = 0;
        MANAGER->unk120[i] = 0;
    }
    MANAGER->unk132 = 0x9000;
    MANAGER->unk130 = 0;
    MANAGER->lists[0] = PS2_ADDR(PS2_NEW PtrList(8));
    MANAGER->lists[1] = PS2_ADDR(PS2_NEW PtrList(8));
    MANAGER->lists[2] = PS2_ADDR(PS2_NEW PtrList(8));
    MANAGER->lists[3] = PS2_ADDR(PS2_NEW PtrList(8));
    MANAGER->lists[4] = PS2_ADDR(PS2_NEW PtrList(8));
    steps_clear(MANAGER);
    if (shadows == 0) {
        return 1;
    }
    MANAGER->shadow_count = shadows;
    MANAGER->shadows = av1_fn_0021ca78(shadows * (s32)sizeof(Shadow), 0x10, 0);
    av1_fn_002175c8(&MANAGER->free_shadows, 0xc0, 0xbc);
    av1_fn_00217620(&MANAGER->free_shadows, MANAGER->shadows, MANAGER->shadow_count, sizeof(Shadow));
    for (layer = 0; layer < 3; layer++) {
        av1_fn_002175c8(&MANAGER->active[layer], 0xc0, 0xbc);
        av1_fn_002175c8(&MANAGER->fading[layer], 0xc0, 0xbc);
    }
    MANAGER->emitter_count = emitters;
    MANAGER->emitters = av1_fn_0021ca78(emitters * (s32)sizeof(Emitter), 0x10, 0);
    av1_fn_0021f030(&MANAGER->free_emitters, 0xc0);
    av1_fn_0021f078(&MANAGER->free_emitters, MANAGER->emitters, MANAGER->emitter_count, sizeof(Emitter));
    av1_fn_0021f030(&MANAGER->used_emitters, 0xc0);
    MANAGER->trail_count = trails;
    MANAGER->trails = av1_fn_0021ca78(trails * 0x90, 0x10, 0);
    av1_fn_0021f030(&MANAGER->free_trails, 0);
    av1_fn_0021f078(&MANAGER->free_trails, MANAGER->trails, MANAGER->trail_count, 0x90);
    av1_fn_0021f030(&MANAGER->used_trails, 0);
    MANAGER->draw_list = av1_fn_0021ca78(MANAGER->shadow_count * 4, 0x10, 0);
    shadow = (Shadow *)PS2_PTR(MANAGER->shadows);
    for (i = 0; i < MANAGER->shadow_count; i++, shadow++) {
        shadow->flags = 0;
        shadow->state = 0;
    }
    emitter = (Emitter *)PS2_PTR(MANAGER->emitters);
    for (i = 0; i < MANAGER->emitter_count; i++, emitter++) {
        emitter->flags = 0;
        emitter->state = 0;
    }
    MANAGER->enabled = 1;
    MANAGER->unk135 = 0;
    MANAGER->paused = 0;
    return 1;
}
