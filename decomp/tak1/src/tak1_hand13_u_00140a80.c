#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 adjust; s16 pad; s32 fn; } Method;
typedef struct {
    s32 bits[7];                /* 0x00 */
    f32 values[8];              /* 0x1c */
    s32 texture;                /* 0x3c */
    s32 enabled : 1;            /* 0x40 */
} Material;
typedef struct {
    s32 bits[7];                /* 0x00 */
    f32 values[8];              /* 0x1c */
    s32 pad3c;
    s32 texture;                /* 0x40 */
    u8 enabled;                 /* 0x44 */
} MaterialState;
typedef struct {
    u8 pad00[0x20];
    s32 scene;                  /* 0x20 */
    s32 material;               /* 0x24 */
    s32 state;                  /* 0x28 */
    u8 pad2c[8];
    s32 light;                  /* 0x34 */
    s32 material_copy;          /* 0x38 */
    s32 mode;                   /* 0x3c */
    s32 time;                   /* 0x40 */
    u8 pad44[0xc];
    ps2_u128 eye;               /* 0x50 */
    u8 pad60[0xc];
    s32 phase;                  /* 0x6c */
    u8 pad70[4];
    f32 fog_far;                /* 0x74 */
    f32 fog_near;               /* 0x78 */
    u8 pad7c[0x25];
    u8 flag_a;                  /* 0xa1 */
    u8 flag_b;                  /* 0xa2 */
} Pass;
typedef struct { u8 pad00[0x18]; s32 buffer; u8 pad1c[4]; s32 pass; } View;
typedef struct { u8 pad00[0x28]; f32 fog_near; f32 fog_far; } Fog;
typedef struct { u8 pad00[0xc8]; Fog fog; u8 flag_a; u8 flag_b; u8 padfa[0xa]; u8 settings[1]; } Game;
typedef struct { u8 pad00[0x24c]; s32 player; u8 pad250[4]; s32 player_ready; } World;
typedef struct { s32 unk0; s32 mode; } DrawState;
typedef struct { s32 now; } Clock;
typedef struct { s32 word[8]; } Lighting;

extern s32 av1_g_0042a8f8;
extern s32 av1_g_0042cdb4;
extern s32 av1_gp_00421628;
extern s32 av1_gp_00421f38;
extern u8 av1_g_00434930[];
extern u8 av1_g_0043f9a0[];
extern const char av1_g_00421b50[]; /* "phase" */
extern const char av1_g_00420ce0[]; /* "plant" */
extern const char av1_g_00420cf8[]; /* "yorbel" */
extern const char av1_g_00421dd0[]; /* "moonstone" */
extern void av1_fn_002aceb0(void);
extern void av1_fn_001420b0(void *view, s32 material, s32 state);
extern void av1_fn_0028e120(s32 light, s32 on);
extern s32 av1_fn_00226b80(s32 modes, s32 mode);
extern s32 av1_fn_001238f8(s32 settings, const char *name);
extern s32 av1_fn_00123dd0(s32 settings, const char *name);
extern void av1_fn_00140758(void *view, s32 value);
extern void av1_fn_00140790(void *view, const void *colour);
extern void av1_fn_00143448(void *view, s32 mode);

#define PASS(v) ((Pass *)PS2_PTR((v)->pass))
#define STATE ((DrawState *)(void *)av1_g_00434930)
#define GAME ((Game *)PS2_PTR(av1_gp_00421628))
#define WORLD ((World *)PS2_PTR(av1_gp_00421f38))
#define SETTINGS (av1_gp_00421628 + 0x104)
#define VTABLE(o, at) (*(s32 *)PS2_PTR((o) + (at)))
#define METHOD(o, at, slot) ((const Method *)PS2_PTR(VTABLE(o, at) + (slot)))

static __inline__ void material_copy(Material *to, const MaterialState *from) {
    to->bits[0] = from->bits[0];
    to->bits[1] = from->bits[1];
    to->bits[2] = from->bits[2];
    to->bits[3] = from->bits[3];
    to->bits[4] = from->bits[4];
    to->bits[5] = from->bits[5];
    to->bits[6] = from->bits[6];
    to->values[0] = from->values[0];
    to->values[1] = from->values[1];
    to->values[2] = from->values[2];
    to->values[3] = from->values[3];
    to->values[4] = from->values[4];
    to->values[5] = from->values[5];
    to->values[6] = from->values[6];
    to->values[7] = from->values[7];
    to->texture = from->texture;
    to->enabled = from->enabled;
}
static __inline__ void world_draw(s32 world, s32 scene, s32 all) {
    const Method *m = METHOD(world, 0, 0x38);
    PS2_CALLFN(void, (s32, s32, s32), m->fn)(world + m->adjust, scene, all);
}
static __inline__ void renderer_lighting(s32 renderer, Lighting *out) {
    const Method *m = METHOD(renderer, 8, 0x88);
    PS2_CALLFN(void, (void *, s32), m->fn)(out, renderer + m->adjust);
}
static __inline__ void pass_set_time(View *view, s32 now) { PASS(view)->time = now; }
static __inline__ s32 world_player(const World *w) { return w->player_ready ? w->player : 0; }
static __inline__ void pass_set_fog(View *view, const Fog *fog) {
    PASS(view)->fog_far = fog->fog_far;
    PASS(view)->fog_near = fog->fog_near;
}

/* Fills the current pass of a view: draws the world into it and records its material, eye point, phase, lighting and fog. */
void func_00140A80(View *view) {
    Lighting lighting;
    s32 phase;
    av1_fn_002aceb0();
    world_draw(av1_gp_00421f38, view->buffer + PASS(view)->scene, 1);
    av1_fn_002aceb0();
    av1_fn_001420b0(view, view->buffer + PASS(view)->material, view->buffer + PASS(view)->state);
    av1_fn_0028e120(view->buffer + PASS(view)->light, 1);
    PASS(view)->mode = STATE->mode;
    pass_set_time(view, ((const Clock *)(const void *)&av1_g_0042cdb4)->now);
    av1_fn_002aceb0();
    material_copy((Material *)PS2_PTR(view->buffer + PASS(view)->material_copy), (const MaterialState *)(const void *)av1_g_0043f9a0);
    av1_fn_002aceb0();
    PASS(view)->eye = *(const ps2_u128 *)PS2_PTR(av1_fn_00226b80(VTABLE(world_player(WORLD), 0x3e3c) + 0x74, 10) + 0x40);
    phase = av1_fn_001238f8(SETTINGS, av1_g_00421b50);
    PASS(view)->phase = phase;
    switch (phase) {
    case 0:
        av1_fn_00140758(view, av1_fn_00123dd0(SETTINGS, av1_g_00420ce0));
        break;
    case 1:
        av1_fn_00140758(view, av1_fn_00123dd0(SETTINGS, av1_g_00420cf8));
        break;
    case 2:
        av1_fn_00140758(view, av1_fn_00123dd0(SETTINGS, av1_g_00421dd0));
        break;
    }
    renderer_lighting(av1_g_0042a8f8, &lighting);
    av1_fn_00140790(view, &lighting);
    PASS(view)->flag_a = GAME->flag_a;
    PASS(view)->flag_b = GAME->flag_b;
    pass_set_fog(view, &GAME->fog);
    av1_fn_002aceb0();
    av1_fn_00143448(view, STATE->mode);
    av1_fn_002aceb0();
}
