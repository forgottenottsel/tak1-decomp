#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s32 id; s32 mask; } TypeId;
typedef struct { s16 delta; s16 p; s32 fn; } VSlot;
typedef struct { u8 p0[0x38]; VSlot destroy; u8 p1[0x20]; VSlot refresh; } ObjectVtbl;
typedef struct { u8 p0[0xc]; s32 parent; f32 matrix[16]; u8 p2[0xb4]; s32 flags; } Model;
typedef struct { s32 type; u8 p0[0x2c]; s32 vt; u8 p1[0xc]; ps2_u128 position; u8 p2[0x54]; s32 model; u8 p3[0x14]; s32 physics; } Object;
typedef struct { u8 p0[0x18]; s32 kind; u8 p1[0xc]; s32 object; u8 p2[0xc]; s32 sound; s32 a3c; s32 a40; u8 p3[0xa0]; s32 flags; } Spawner;
extern u8 av1_g_00437778[];
extern u8 av1_g_004442a8[];
extern s32 av1_gp_0042c860[2];
extern s32 av1_g_0042c820;
extern s32 av1_g_0042c824;
extern s32 av1_g_0042c830;
extern s32 av1_g_0042c834;
extern s32 av1_g_0042c850;
extern s32 av1_g_0042c854;
extern void av1_fn_001bad48(void *o, ps2_u128 position, f32 angle);
extern void av1_fn_002712c0(void *a0);
extern void av1_fn_002757c8(void);
extern void av1_fn_002893c0(void *model, s32 on, s32 target);
extern void av1_fn_00289418(void *model, s32 a1);
extern void av1_fn_00289468(void *model, s32 a1);
extern void av1_fn_002aa0b8(s32 sound);
extern void av1_fn_002bf758(s32 a0);
extern void av1_fn_002bfc70(s32 a0);
extern void av1_fn_002c3a80(void *a0, u32 event, s32 a2, s32 a3, void *a4);
extern void av1_fn_002db8b8(s32 physics);
extern void av1_fn_002dcc98(void *o, s32 a1, s32 a2);
extern s32 av1_fn_002dcdb8(void *o, s32 a1);
extern void av1_fn_002dd0b8(void *o, s32 slot, s32 a2);
extern void av1_fn_002eff58(void *o);
extern void av1_fn_0030d218(void *o, s32 a1);
extern void av1_fn_00328728(void *o, const f32 *angles);
extern void av1_fn_0032ee80(void *o);
extern s32 av1_fn_00333308(const void *matrix, f32 *angles);
extern f32 av1_fn_0037cdc8(f32 x, f32 z);
static __inline__ ps2_u128 vec_load(const u8 *p, s32 offset) { ps2_u128 q; f32 x = *(const f32 *)(const void *)(p + offset); f32 y = *(const f32 *)(const void *)(p + offset + 4); f32 z = *(const f32 *)(const void *)(p + offset + 8); PS2_MMI_PEXTLW_NV(q, z, x); PS2_MMI_PEXTLW_NV(q, y, q); return q; }
static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ const TypeId *player_type(void) { return ((const TypeId *)(const void *)av1_gp_0042c860); }
static __inline__ s32 is_player(const Object *o) { return (o->type & player_type()->mask) == player_type()->id; }

/* Undoes what a trigger did when it fired: stops its sound, or resets or destroys the object it spawned. */
void func_00108120(Spawner *self) {
    switch (self->kind) {
    case 5:
        if (self->sound != 0) av1_fn_002aa0b8(self->sound);
        break;
    case 8:
        av1_fn_002757c8();
        self->a3c = 0;
        self->a40 = 0;
        break;
    case 9:
        av1_fn_002712c0(av1_g_00437778);
        break;
    case 2: {
        Object *object = (Object *)PS2_PTR(self->object);
        if (object == 0) break;
        if (is_player(object)) {
            *(u8 *)PS2_PTR(*(s32 *)(void *)((u8 *)object + 0x42c) + 8) = 0;
            if (self->flags & 0x8000) av1_fn_002dd0b8(object, ((u8 *)object)[0x42b5], 0);
            if (self->flags & 0x10000) av1_fn_002dd0b8(object, ((u8 *)object)[0x42b4], 0);
            if (self->flags & 0x20000) av1_fn_002dd0b8(object, ((u8 *)object)[0x42b3], 0);
        }
        if (self->flags & 8) {
            if (self->object != 0) PS2_CALLFN(void, (void *self, s32 a1), ((const ObjectVtbl *)PS2_PTR(((Object *)PS2_PTR(self->object))->vt))->destroy.fn)((u8 *)PS2_PTR(self->object) + ((const ObjectVtbl *)PS2_PTR(((Object *)PS2_PTR(self->object))->vt))->destroy.delta, 3);
            self->object = 0;
            break;
        }
        if (is_player((Object *)PS2_PTR(self->object))) {
            const u8 *m = (const u8 *)PS2_PTR(((Object *)PS2_PTR(self->object))->model);
            ps2_u128 position, forward;
            m += 0x10;
            position = vec_load(m, 0x30);
            forward = vec_load(m, 0x20);
            av1_fn_001bad48((Object *)PS2_PTR(self->object), position, av1_fn_0037cdc8(vec_x(forward), vec_z(forward)));
        } else {
            f32 angles[4];
            const u8 *m = (const u8 *)PS2_PTR(((Object *)PS2_PTR(self->object))->model);
            ps2_u128 position;
            m += 0x10;
            position = vec_load(m, 0x30);
            av1_fn_00333308(m, angles);
            ((Object *)PS2_PTR(self->object))->position = position;
            av1_fn_00328728((Object *)PS2_PTR(self->object), angles);
        }
        PS2_CALLFN(void, (void *self, s32 a1), ((const ObjectVtbl *)PS2_PTR(((Object *)PS2_PTR(self->object))->vt))->refresh.fn)((u8 *)PS2_PTR(self->object) + ((const ObjectVtbl *)PS2_PTR(((Object *)PS2_PTR(self->object))->vt))->refresh.delta, 0);
        av1_fn_00289418((Model *)PS2_PTR(((Object *)PS2_PTR(self->object))->model), 0);
        av1_fn_00289468((Model *)PS2_PTR(((Object *)PS2_PTR(self->object))->model), 1);
        av1_fn_002dcc98((Object *)PS2_PTR(self->object), -1, 0);
        if (((Model *)PS2_PTR(((Object *)PS2_PTR(self->object))->model))->parent != 0) av1_fn_002bfc70(av1_fn_002dcdb8((Object *)PS2_PTR(self->object), 0));
        if (self->flags & 0x2000) av1_fn_002bf758(av1_fn_002dcdb8((Object *)PS2_PTR(self->object), 0));
        av1_fn_002893c0((Model *)PS2_PTR(((Object *)PS2_PTR(self->object))->model), 0, -1);
        av1_fn_002c3a80(av1_g_004442a8, 0x300ce, 0, 0, (Object *)PS2_PTR(self->object));
        if (self->flags & 0x20) av1_fn_002eff58((Object *)PS2_PTR(self->object));
        if ((((Object *)PS2_PTR(self->object))->type & av1_g_0042c824) == av1_g_0042c820) {
            ((u8 *)PS2_PTR(self->object))[0x285] = 0;
            {
                Object *npc = (Object *)PS2_PTR(self->object);
                s32 on = (self->flags >> 6) & 1;
                if (((u8 *)npc)[0x285] == 0) {
                    ((u8 *)npc)[0x286] = on;
                    av1_fn_0032ee80(npc);
                }
            }
            if ((((Object *)PS2_PTR(self->object))->type & av1_g_0042c834) == av1_g_0042c830) av1_fn_0030d218((Object *)PS2_PTR(self->object), (self->flags >> 4) & 1);
            if ((((Object *)PS2_PTR(self->object))->type & av1_g_0042c854) == av1_g_0042c850) {
                Object *boss = (Object *)PS2_PTR(self->object);
                ((u8 *)boss)[0x568] = 0;
                ((Model *)PS2_PTR(boss->model))->flags &= 0xfeffffff;
            }
        }
        if (((Object *)PS2_PTR(self->object))->physics != 0) av1_fn_002db8b8(((Object *)PS2_PTR(self->object))->physics);
        break;
    }
    }
}
