#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;

typedef struct Shadow {
    s32 pad00;
    u32 flags;          /* 0x04 */
    s32 pad08;
    s32 owner;          /* 0x0c */
    Vec3 position;      /* 0x10 */
    s32 pad1c;
    ps2_u128 pad20;
    f32 fade;           /* 0x30 */
    u8 pad34[0x4c];
    f32 depth;          /* 0x80 */
    u8 pad84[0xc];
    f32 size[2];        /* 0x90 */
    u8 pad98[0xb];
    u8 visible;         /* 0xa3 */
    u8 pada4[0x1c];
    s32 next;           /* 0xc0 */
} Shadow;

typedef struct { s32 first; s32 pad04[3]; } ShadowList;

typedef struct {
    u8 pad000[0x20];
    ShadowList active[3];   /* 0x020: one list per layer */
    ShadowList fading[3];   /* 0x050 */
    u8 pad080[0x74];
    s32 draw_list;          /* 0x0f4 */
    s32 draw_count;         /* 0x0f8 */
    u8 pad0fc[0x18];
    s32 layer_on[3];        /* 0x114 */
    u8 pad120[0x14];
    u8 enabled;             /* 0x134 */
    u8 pad135;
    u8 paused;              /* 0x136 */
    u8 pad137[0x29];
    u8 timer_on;            /* 0x160 */
    u8 pad161[0x13];
    f32 timer_end;          /* 0x174 */
    f32 timer;              /* 0x178 */
    u8 pad17c[0x94];
    u8 busy;                /* 0x210 */
} ShadowManager;

#define SHADOW(address) ((Shadow *)PS2_PTR(address))
#define MANAGER (*(ShadowManager *)(void *)av1_g_00440d10)

extern u8 av1_g_00440d10[];
extern u8 av1_g_0043f9a0[];
extern void av1_fn_00217798(void *list, void *node);
extern void av1_fn_00217960(void *list, void *node);
extern s32 av1_fn_0029f7c0(s32, s32);
extern void av1_fn_0029f830(s32, s32);
extern void av1_fn_002a3328(void);
extern void av1_fn_002a36a8(void);
extern void av1_fn_002a5f50(void *shadow, s32 view);
extern void av1_fn_002a73b0(void *shadow);

enum { QUEUED = 0x1, IN_VIEW = 0x800, OWNER_HIDDEN = 0x2000 };

typedef struct { u8 pad00[0x1c]; f32 step; } Clock;
typedef struct { u8 pad00[0x54]; u32 flags; } Owner;

#define STEP (((const Clock *)(const void *)av1_g_0043f9a0)->step)

static __inline__ s32 nearly_zero(f32 x) {
    s32 zero = 1;
    PS2_FPU_ABS_S(x, x);
    if (!(x < 1e-7f)) zero = 0;
    return zero;
}
/* Updates all shadows and draws them layer by layer. */
void func_002A33A8(void) {
    s32 i, j, view;
    Shadow *shadow, *next;

    if (MANAGER.paused || !MANAGER.enabled || nearly_zero(STEP)) return;
    MANAGER.busy = 1;
    for (i = 0; i < 3; i++) {
        for (next = SHADOW(MANAGER.active[i].first); next;) {
            shadow = next;
            next = SHADOW(shadow->next);
            if (!(shadow->flags & IN_VIEW) && !(((const Owner *)PS2_PTR(shadow->owner))->flags & OWNER_HIDDEN)) {
                av1_fn_002a73b0(shadow);
            }
        }
    }
    av1_fn_002a36a8();
    av1_fn_002a3328();
    view = av1_fn_0029f7c0(0, 3);
    if (view) av1_fn_0029f830(0, 0);
    for (i = 0; i < 3; i++) {
        if (!MANAGER.layer_on[i]) continue;
        for (next = SHADOW(MANAGER.fading[i].first); next;) {
            shadow = next;
            next = SHADOW(shadow->next);
            shadow->fade -= STEP;
            if (shadow->fade <= 0.0f) {
                av1_fn_00217798(&MANAGER.fading[i], shadow);
                av1_fn_00217960(&MANAGER.active[i], shadow);
            }
        }
        if (!MANAGER.active[i].first) {
            MANAGER.busy = 0;
            continue;
        }
        MANAGER.draw_count = 0;
        for (shadow = SHADOW(MANAGER.active[i].first); shadow; shadow = SHADOW(shadow->next)) {
            ((s32 *)PS2_PTR(MANAGER.draw_list))[MANAGER.draw_count++] = PS2_ADDR(shadow);
            shadow->flags |= QUEUED;
        }
        for (j = 0; j < MANAGER.draw_count; j++) {
            shadow = SHADOW(((const s32 *)PS2_PTR(MANAGER.draw_list))[j]);
            if (shadow->flags & QUEUED) av1_fn_002a5f50(shadow, view);
        }
    }
    if (MANAGER.timer_on) {
        MANAGER.timer += STEP;
        if (MANAGER.timer > MANAGER.timer_end) MANAGER.timer_on = 0;
    }
    MANAGER.busy = 0;
}
