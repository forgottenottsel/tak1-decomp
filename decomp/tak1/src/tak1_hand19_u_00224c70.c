#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 delta; s16 pad2; s32 fn; } Method;
typedef struct { u8 pad00[0x30]; Method stop; u8 pad38[0x20]; Method focus; } Methods;
typedef struct { u8 pad00[0x30]; s32 methods; u8 pad34[0xc]; ps2_u128 position; } Target;
typedef struct {
    u8 pad00[0xc];
    s32 methods;       /* 0x0c */
    s32 target;        /* 0x10 */
    u8 pad14[0x1c];
    ps2_u128 goal;     /* 0x30 */
    ps2_u128 eye;      /* 0x40 */
    ps2_u128 focus;    /* 0x50 */
    ps2_u128 look;     /* 0x60 */
    s32 pending;       /* 0x70 */
    u8 pad74[0x2c];
    u8 fixed;          /* 0xa0 */
    u8 pada1[3];
    f32 blend;         /* 0xa4 */
    u8 pada8[8];
    ps2_u128 old_eye;  /* 0xb0 */
    ps2_u128 old_look; /* 0xc0 */
} Camera;

extern f32 av1_g_0043f9bc[]; /* seconds since the last frame */
extern f32 av1_gp_00428184;  /* height above the target */
extern f32 av1_gp_00428190;  /* distance behind the target */
extern u8 av1_g_700023d0[]; /* up */
extern ps2_u128 av1_fn_00224ee8(void *self, const void *way);
extern ps2_u128 av1_fn_002251b8(void *self, const void *goal, const void *look);
extern void av1_fn_002269d0(const void *eye, const void *look, const void *up, void *view);

static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 vec_scale(ps2_u128 v, f32 s) {
    ps2_u128 k;
    ps2_u128 r;
    PS2_VU0J_QMTC2(k, s);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, k);
    return r;
}
static __inline__ f32 square_root(f32 x) {
    f32 r;
    PS2_FPU_SQRT_S(r, x);
    return r;
}
static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
/* Length of a vector, in the low lane. */
static __inline__ ps2_u128 vec_length(ps2_u128 v) {
    ps2_u128 one;
    ps2_u128 d;
    ps2_u128 r;
    PS2_VU0J_ACC(acc);
    f32 length;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, d, v, v);
    PS2_VU0J_ADDAY_T(acc, d);
    PS2_VU0J_MADDZK_T(one, one, acc, d);
    PS2_VU0J_QMFC2(r, one);
    length = square_root(lane_x(r));
    PS2_FPU_MFC1_Q(r, length);
    return r;
}
static __inline__ f32 distance(ps2_u128 a, ps2_u128 b) { return lane_x(vec_length(vec_sub(a, b))); }

/* Moves `v` the rest of the way: `t` = 0 leaves it at `from`. */
static __inline__ void blend_from(ps2_u128 *v, const ps2_u128 *from, f32 t) {
    *v = vec_sub(*v, *from);
    *v = vec_scale(*v, t);
    *v = vec_add(*v, *from);
}
static __inline__ const ps2_u128 *target_focus(const Camera *self) {
    s32 target = self->target;
    const Method *m = &((const Methods *)PS2_PTR(((const Target *)PS2_PTR(target))->methods))->focus;
    return PS2_CALLFN(const ps2_u128 *, (s32), m->fn)(target + m->delta);
}
static __inline__ void camera_stop(Camera *self) {
    const Method *m = &((const Methods *)PS2_PTR(self->methods))->stop;
    PS2_CALLFN(void, (s32, s32), m->fn)(PS2_ADDR(self) + m->delta, 0);
}

/* Per-frame update of a camera that follows its target, with a blend from where it was. */
void func_00224C70(Camera *self, void *view) {
    f32 seconds;
    ps2_u128 way;
    ps2_u128 look;
    if (self->fixed) {
        av1_fn_002269d0(&self->eye, &self->look, av1_g_700023d0, view);
        return;
    }
    seconds = av1_g_0043f9bc[0];
    if (self->pending > 0) {
        camera_stop(self);
        self->pending = 0;
    }
    way = vec_sub(*target_focus(self), self->focus);
    look = av1_fn_00224ee8(self, &way);
    self->goal = av1_fn_002251b8(self, &self->goal, &look);
    if (square_root(av1_gp_00428184 * av1_gp_00428184 + av1_gp_00428190 * av1_gp_00428190) * 1.5f < distance(self->goal, ((const Target *)PS2_PTR(self->target))->position))
        camera_stop(self);
    if (self->blend > 0.0f) {
        f32 t = seconds / self->blend;
        ps2_u128 eye;
        ps2_u128 at;
        if (t > 1.0f) t = 1.0f;
        eye = self->eye;
        at = look;
        blend_from(&eye, &self->old_eye, t);
        blend_from(&at, &self->old_look, t);
        av1_fn_002269d0(&eye, &at, av1_g_700023d0, view);
        self->old_eye = eye;
        self->old_look = at;
        self->blend -= seconds;
    } else {
        av1_fn_002269d0(&self->eye, &look, av1_g_700023d0, view);
    }
    self->focus = *target_focus(self);
    self->look = look;
}
