#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x; f32 y; f32 z; } Vec3;
typedef struct { f32 m[16]; } Matrix;
typedef struct { s32 p0; Vec3 center; } Model;
typedef struct { s32 model[2]; union { f32 distance; s32 last_model; } near_; f32 far_; } Lods;
typedef struct { s16 p0; u16 count; } AnimSet;
typedef struct { s16 delta; s16 p; s32 fn; } VSlot;
typedef struct { u8 p0[0x20]; VSlot update_bounds; } ControllerVtbl;
typedef struct { u8 p0; u8 type_flags; u16 flags; u8 p1[0xc]; Matrix matrix; Vec3 center; f32 radius; Vec3 min; Vec3 max; s32 model; u8 p2[0xec]; s32 anims; } Actor;
typedef struct { u8 p0[0x2c]; s32 actor; u8 p1[0x70]; Matrix matrix; f32 event_time; u8 p2[0x70]; s32 looped; u8 p3[4]; u8 name[0x64]; s32 event; } Cutscene;
extern void av1_fn_0010b388(void *self);
extern s32 av1_fn_0010b390(void *self, s32 a1, s32 a2, s32 a3);
extern s32 av1_fn_0010b550(void *self);
extern void av1_fn_0010bbd0(void *self, f32 time);
extern void av1_fn_0010bd88(void *self);
extern s32 av1_fn_0010c350(void *self);
extern s32 av1_fn_0010c550(void *self);
extern s32 av1_fn_0010c618(void *self);
extern void av1_fn_0010c830(void *self, s32 on);
extern s32 av1_fn_0010cbc8(void *self);
extern const char *av1_fn_00298c70(void *anims, s32 index);
extern s32 av1_fn_002b9680(void *actor, s32 anim, s32 a2, s32 flags);
extern u32 av1_fn_00381438(const char *s);
extern s32 av1_fn_00385390(const char *a, const char *b, u32 n);
static __inline__ void mat_copy(Matrix *dst, const Matrix *src) {
    dst->m[0] = src->m[0]; dst->m[1] = src->m[1]; dst->m[2] = src->m[2]; dst->m[3] = src->m[3]; dst->m[4] = src->m[4]; dst->m[5] = src->m[5]; dst->m[6] = src->m[6]; dst->m[7] = src->m[7]; dst->m[8] = src->m[8]; dst->m[9] = src->m[9]; dst->m[10] = src->m[10]; dst->m[11] = src->m[11]; dst->m[12] = src->m[12]; dst->m[13] = src->m[13]; dst->m[14] = src->m[14]; dst->m[15] = src->m[15];
}
static __inline__ ps2_u128 vec_pack(f32 x, f32 y, f32 z) { ps2_u128 q; PS2_MMI_PEXTLW_NV(q, z, x); PS2_MMI_PEXTLW_NV(q, y, q); return q; }
static __inline__ ps2_u128 mat_transform(const f32 *m, const Vec3 *v) {
    f32 x = v->x, y = v->y, z = v->z;
    f32 px = x * m[0] + y * m[4] + z * m[8] + m[12];
    f32 py = x * m[1] + y * m[5] + z * m[9] + m[13];
    f32 pz = x * m[2] + y * m[6] + z * m[10] + m[14];
    return vec_pack(px, py, pz);
}
static __inline__ void vec3_store(Vec3 *out, ps2_u128 q) { f32 y, z; PS2_MMI_SW_W0(&out->x, q); PS2_MMI_PROT3W_W1_NV(y, q); out->y = y; PS2_MMI_PEXTUW_Z_W2_NV(z, q); out->z = z; }
static __inline__ void vec_set(Vec3 *out, f32 x, f32 y, f32 z) { out->x = x; out->y = y; out->z = z; }
static __inline__ void vec3_sub(Vec3 *out, const Vec3 *a, const f32 *s) { *out = *a; vec_set(out, a->x - *s, a->y - *s, a->z - *s); }
static __inline__ void vec3_add(Vec3 *out, const Vec3 *a, const f32 *s) { vec_set(out, a->x + *s, a->y + *s, a->z + *s); }
/* Picks the detail level for a viewing distance; the last one shares its slot with the near limit. */
static __inline__ const Model *actor_model(const Actor *a, f32 distance) {
    const Lods *lods;
    if (!(a->flags & 4)) return (const Model *)PS2_PTR(a->model);
    lods = (const Lods *)PS2_PTR(a->model);
    if (distance < lods->near_.distance) return (const Model *)PS2_PTR(lods->model[0]);
    if (distance < lods->far_) return (const Model *)PS2_PTR(lods->model[1]);
    return (const Model *)PS2_PTR(lods->near_.last_model);
}

/* Advances an animated cutscene actor to the given time: runs the due events, poses it and updates its bounds. */
s32 func_00109770(Cutscene *self, f32 time) {
    while (self->event_time <= time) {
        if (av1_fn_0010cbc8(self) == 0) return 0;
        switch (self->event) {
        case 3: {
            s32 i;
            s32 found;
            if (av1_fn_0010b390(self, 17, -1, -1) == 0) return 0;
            found = 0;
            for (i = 0; i < ((AnimSet *)PS2_PTR(((Actor *)PS2_PTR(self->actor))->anims))->count; i++) {
                const char *anim = av1_fn_00298c70((AnimSet *)PS2_PTR(((Actor *)PS2_PTR(self->actor))->anims), i);
                if (av1_fn_00385390((const char *)self->name, anim, av1_fn_00381438((const char *)self->name)) == 0) {
                    found = 1;
                    break;
                }
            }
            if (!found) return 0;
            if (av1_fn_0010b390(self, 29, -1, -1) == 0) return 0;
            av1_fn_002b9680((Actor *)PS2_PTR(self->actor), i, 0, self->looped ? 0x40 : 0);
            break;
        }
        case 5:
            if (av1_fn_0010c350(self) == 0) return 0;
            break;
        case 6:
            if (av1_fn_0010c550(self) == 0) return 0;
            break;
        case 8:
            if (av1_fn_0010c618(self) == 0) return 0;
            break;
        case 10:
            av1_fn_0010c830(self, 0);
            break;
        case 11:
            av1_fn_0010c830(self, 1);
            break;
        default:
            av1_fn_0010b388(self);
            return 0;
        }
        if (av1_fn_0010b550(self) == 0) return 0;
    }
    av1_fn_0010bbd0(self, time);
    av1_fn_0010bd88(self);
    mat_copy(&((Actor *)PS2_PTR(self->actor))->matrix, &self->matrix);
    {
        Actor *actor = (Actor *)PS2_PTR(self->actor);
        if (actor->type_flags & 0x20) {
            void *controller = PS2_PTR(actor->model);
            const ControllerVtbl *vt = *(const ControllerVtbl **)controller;
            PS2_CALLFN(void, (void *self, void *actor), vt->update_bounds.fn)((u8 *)controller + vt->update_bounds.delta, actor);
        } else {
            const Model *model = actor_model(actor, 0.0f);
            if (model != 0) {
                Vec3 corner;
                vec3_store(&actor->center, mat_transform(actor->matrix.m, &model->center));
                vec3_sub(&corner, &actor->center, &actor->radius);
                actor->min = corner;
                vec3_add(&corner, &actor->center, &actor->radius);
                actor->max = corner;
            }
        }
    }
    return 1;
}
