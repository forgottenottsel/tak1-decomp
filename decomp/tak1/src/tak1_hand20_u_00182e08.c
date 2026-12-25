#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 delta; s16 pad; s32 fn; } Slot;
typedef struct { Slot slots[13]; } Vtbl;
typedef struct { u8 unk0[0x38]; s32 target; } Route;
typedef struct { u8 unk0[0xf0]; s32 tracks[4]; } Model;
typedef struct { s32 owner; u8 unk4[0x10]; s32 next; } ListNode;

typedef struct {
    u8 unk0[0x30];
    s32 vtbl;                 /* 0x030 */
    u8 unk34[0xc];
    ps2_u128 position;        /* 0x040 */
    u8 unk50[0x30];
    ps2_u128 velocity;        /* 0x080 */
    u8 unk90[0x14];
    s32 model;                /* 0x0a4 */
    u8 unka8[0x64];
    f32 unk10c;
    u8 unk110[0x20];
    s32 start_time;           /* 0x130 */
    u8 unk134[0x444];
    f32 unk578;
    u8 unk57c[0xc];
    s32 unk588;
    u8 unk58c[0x64];
    s32 route;                /* 0x5f0 */
    u8 unk5f4[0x1bc];
    f32 reach;                /* 0x7b0 */
    u8 unk7b4[0x14];
    s32 kind;                 /* 0x7c8 */
    u8 unk7cc[8];
    f32 unk7d4;
    u8 unk7d8;
    u8 unk7d9[7];
    s32 unk7e0;
    u8 unk7e4;
    u8 unk7e5[7];
    s32 unk7ec, unk7f0;
    f32 unk7f4;
    s32 unk7f8, unk7fc;
    u8 unk800[8];
    u8 unk808, unk809;
    u8 broken;                /* 0x80a */
    u8 parts[6];              /* 0x80b */
    u8 unk811, unk812, unk813, unk814, unk815, unk816;
    u8 unk817[5];
    f32 turn_range;           /* 0x81c */
    f32 attack_speed;         /* 0x820 */
    f32 look_ahead;           /* 0x824 */
    f32 patrol_speed;         /* 0x828 */
    f32 unk82c;
    u8 unk830[0x20];
    ps2_u128 start_position;  /* 0x850 */
    f32 start_angle;          /* 0x860 */
    u8 unk864[0xc];
    ps2_u128 goal;            /* 0x870 */
    u8 unk880[0x40];
    ps2_u128 gas_axis;        /* 0x8c0 */
    ps2_u128 gas_position;    /* 0x8d0 */
    s32 gas_effect;           /* 0x8e0 */
    s32 electric_effect;      /* 0x8e4 */
    s32 flash_effect;         /* 0x8e8 */
    s32 fuse_effect;          /* 0x8ec */
    u8 unk8f0;
    u8 unk8f1[3];
    s32 dizzy_emitter;        /* 0x8f4 */
} Gremlin;

extern const s32 av1_g_003e2828[]; /* names of the thirteen parts of an armoured gremlin */
extern const s32 av1_g_003e2878[]; /* per kind: skeleton */
extern const s32 av1_g_003e2890[][2]; /* per kind: animation clip and extra clip */
extern const s32 av1_g_003e28b8[]; /* per kind: name of the model */
extern const char av1_g_003f97e0[];
extern const char av1_g_003f97f8[];
extern const char av1_g_00424468[];
extern const char av1_g_00424470[]; /* "kamakazi_flash" */
extern const char av1_g_00424480[]; /* "kamakazi_fuse" */
extern const char av1_g_00424490[]; /* "patrolSpeed" */
extern const char av1_g_004244a0[]; /* "attackSpeed" */
extern const char av1_g_004244b0[];
extern const char av1_g_004244c0[]; /* "wing1left" */
extern const char av1_g_004244d0[]; /* "wing1right" */
extern const char av1_g_004244e0[]; /* "GremGasElectric" */
extern const char av1_g_004244f0[]; /* "ElectricGremlin" */
extern const char av1_g_00424500[]; /* "dizzyEmitter" */
extern s32 av1_g_0042ad84;

extern s32 av1_fn_002a0288(void);
extern void av1_fn_002dd3f0(void *self, s32 mode);
extern void av1_fn_0029cf08(s32 effect);
extern s32 av1_fn_002dcde0(void *self, const char *name);
extern s32 av1_fn_0029c5e0(const char *name, void *self, s32 bone, f32 delay);
extern void av1_fn_0029d018(s32 effect, s32 on);
extern void av1_fn_002de550(void *self, s32 model, s32 slot, const char *name);
extern void av1_fn_002de4f8(void *self, s32 model, s32 slot);
extern void av1_fn_00288b60(s32 model);
extern void av1_fn_002b8610(s32 model, s32 track);
extern s32 av1_fn_002dcb50(void *self, s32 name, s32 skeleton, s32 clip, s32 a4, s32 extra, s32 mask);
extern void av1_fn_002be3e0(s32 model, s32 a1, const char *name, f32 value);
extern void av1_fn_002be390(s32 model, s32 a1, const char *name, s32 value);
extern s32 av1_fn_002dcd88(void *self, const char *name, u8 *index);
extern void av1_fn_002dd0b8(void *self, s32 index, s32 hidden);
extern void av1_fn_00158448(void *self, s32 a1);
extern void av1_fn_003290d8(void *self, f32 x, f32 y, f32 z);
extern void av1_fn_0031d358(void *self);
extern ps2_u128 av1_fn_00186e50(void *self, f32 distance);
extern void av1_fn_0031eba0(s32 route, void *goal, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9, f32 f0, f32 f1, f32 f2);
extern s32 av1_fn_001c1950(ps2_u128 position);
extern void av1_fn_003215f0(void *route);
extern s32 av1_fn_002dccf0(void *self, s32 bits, s32 a2, s32 a3, s32 a4);
extern void av1_fn_0030e208(void *self, f32 f0);
extern void av1_fn_0032f068(void *self, s32 a1);
extern void av1_fn_002eff90(void *self);
extern void av1_fn_00189e88(void *self);
extern s32 av1_fn_002a8610(const char *name, void *position, s32 a2, void *axis, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);
extern s32 av1_fn_002a8ba0(s32 effect);
extern void av1_fn_0030c308(void *self, s32 a1);
extern void av1_fn_00189ad8(void *self, s32 a1);

static __inline__ ps2_u128 vec3(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_MOVE_NV(f, v); return f; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ ps2_u128 vec3_from(ps2_u128 v) { return vec3(lane_x(v), lane_y(v), lane_z(v)); }

static __inline__ void effect_drop(s32 *effect) {
    if (*effect) {
        av1_fn_0029cf08(*effect);
        *effect = 0;
    }
}
/* Makes a route lead to whatever stands at the given position. */
static __inline__ void route_target(Route *route, ps2_u128 position) {
    route->target = av1_fn_001c1950(position);
    av1_fn_003215f0(route);
}
/* All parts are there unless the gremlin starts broken. */
static __inline__ void parts_reset(Gremlin *self) {
    s32 i;
    for (i = 0; i < 6; i++) {
        if (self->broken) self->parts[i] = 0;
        else self->parts[i] = 1;
    }
}
/* Whether an object is in the list of active ones. */
static __inline__ s32 is_listed(const void *self) {
    s32 node;
    for (node = *(s32 *)PS2_PTR(av1_g_0042ad84 + 0x2c); node; node = ((ListNode *)PS2_PTR(node))->next) {
        if ((s32)PS2_ADDR(self) == ((ListNode *)PS2_PTR(node))->owner) return 1;
    }
    return 0;
}

/* Puts a gremlin back into its starting state: place, model of its kind, effects, visible parts and route. */
void func_00182E08(Gremlin *self) {
    s32 i;
    u8 listed;

    self->unk578 = -100000.0f;
    self->position = vec3_from(self->start_position);
    self->unk7d4 = 0.3f;
    self->unk7d8 = 0;
    if (self->unk812) self->unk7d4 = 0.6f;
    self->start_time = av1_fn_002a0288();
    av1_fn_002dd3f0(self, 1);
    self->unk10c = 0.35f;
    self->unk7e0 = -1;
    self->unk7e4 = 0;
    self->unk7ec = 0;
    self->unk7f0 = 0;
    self->unk7f4 = 0.0f;
    self->unk7f8 = 0;
    self->unk7fc = 0;
    if (self->kind == 1) self->unk815 = 0;
    else self->unk815 = 1;
    self->unk816 = 0;
    if (self->kind == 1) {
        s32 bone;
        effect_drop(&self->flash_effect);
        effect_drop(&self->fuse_effect);
        bone = av1_fn_002dcde0(self, av1_g_00424468);
        self->flash_effect = av1_fn_0029c5e0(av1_g_00424470, self, bone, 0.0f);
        self->fuse_effect = av1_fn_0029c5e0(av1_g_00424480, self, bone, 0.0f);
        av1_fn_0029d018(self->flash_effect, 0);
        av1_fn_0029d018(self->fuse_effect, 0);
    }
    if (self->kind == 2) self->unk588 = 0;
    if (self->kind == 0) {
        if (self->unk812) {
            av1_fn_002de550(self, self->model, 1, av1_g_003f97e0);
            av1_fn_002de4f8(self, self->model, 1);
        } else if (self->unk809) {
            av1_fn_002de550(self, self->model, 1, av1_g_003f97f8);
            av1_fn_002de4f8(self, self->model, 1);
        }
        if (self->unk814) {
            u8 index;
            self->kind = 2;
            av1_fn_00288b60(self->model);
            for (i = 0; i < 4; i++) {
                if (((Model *)PS2_PTR(self->model))->tracks[i]) av1_fn_002b8610(self->model, i);
            }
            av1_fn_002dcb50(self, av1_g_003e28b8[self->kind], av1_g_003e2878[self->kind], av1_g_003e2890[self->kind][0], 0,
                            av1_g_003e2890[self->kind][1], 0xffff);
            av1_fn_002be3e0(self->model, 0, av1_g_00424490, self->patrol_speed);
            av1_fn_002be3e0(self->model, 0, av1_g_004244a0, self->attack_speed);
            av1_fn_002be3e0(self->model, 0, av1_g_004244b0, self->look_ahead);
            self->unk588 = 0;
            av1_fn_002dcd88(self, av1_g_004244c0, &index);
            av1_fn_002dd0b8(self, index, 1);
            av1_fn_002dcd88(self, av1_g_004244d0, &index);
            av1_fn_002dd0b8(self, index, 1);
        }
    }
    av1_fn_00158448(self, 0);
    if (self->kind == 3 && !self->unk809) av1_fn_00158448(self, 1);
    av1_fn_003290d8(self, self->start_angle, 0.0f, 0.0f);
    self->unk808 = 0;
    av1_fn_0031d358(self);
    self->goal = av1_fn_00186e50(self, self->look_ahead);
    av1_fn_0031eba0(self->route, &self->goal, -1, -1, -1, 1, 1, 0, 1, 0, self->look_ahead, self->unk82c, self->reach);
    route_target((Route *)PS2_PTR(self->route), self->position);
    if (self->reach < 2.0f) self->turn_range = 2.0f;
    else self->turn_range = self->reach;
    av1_fn_002dccf0(self, 0x300, 1, 1, 0);
    if (av1_g_003e2890[self->kind][1]) av1_fn_002dccf0(self, 0, 1, 0, 1);
    if (self->kind == 3) av1_fn_0030e208(self, 0.3f);
    else av1_fn_0030e208(self, 0.15f);
    self->unk811 = 0;
    parts_reset(self);
    if (self->kind == 3) {
        s32 hidden = self->broken != 0;
        u32 part;
        u8 index;
        for (part = 0; part < 13; part++) {
            av1_fn_002dcd88(self, (const char *)PS2_PTR(av1_g_003e2828[part]), &index);
            av1_fn_002dd0b8(self, index, hidden);
        }
    }
    {
        const Slot *slot = &((const Vtbl *)PS2_PTR(self->vtbl))->slots[12];
        PS2_CALLFN(void, (void *, s32), slot->fn)((u8 *)self + slot->delta, 1);
    }
    av1_fn_0032f068(self, 1);
    listed = is_listed(self);
    if (listed) av1_fn_002eff90(self);
    if (self->unk8f0) av1_fn_00189e88(self);
    if (self->kind == 3) {
        if (!self->gas_effect) {
            self->gas_position = self->position;
            self->gas_effect = av1_fn_002a8610(av1_g_004244e0, &self->gas_position, 0, &self->gas_axis, 1, 0, 0, 0, -1);
        }
        av1_fn_002a8ba0(self->gas_effect);
        if (!self->electric_effect) {
            self->electric_effect = av1_fn_002a8610(av1_g_004244f0, &self->position, 0, 0, 0, 0, 0, 0, -1);
        }
        av1_fn_002a8ba0(self->electric_effect);
    }
    self->velocity = vec3(0.0f, 0.0f, 0.0f);
    av1_fn_0030c308(self, 0);
    av1_fn_00189ad8(self, 0);
    if (self->kind == 3) self->unk7f4 = 0.5f;
    av1_fn_002be390(self->model, 0, av1_g_00424500, self->dizzy_emitter);
}
