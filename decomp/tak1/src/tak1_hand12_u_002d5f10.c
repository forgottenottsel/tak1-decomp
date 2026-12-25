#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_0042cdf0[8]; /* random number generator */
extern void *av1_fn_0021d208(s32);
extern s32 av1_fn_002d27d8(void *);
extern f32 av1_fn_002c5f90(void *, f32, f32);

typedef struct {
    u8 pad_00[0x20];
    f32 length;         /* 0x20 */
    u8 pad_24[0xc];
} Segment;

enum { PATH_OWNS_POINTS = 0x4, PATH_OWNS_TANGENTS = 0x10 };

typedef struct {
    u8 pad_00[0xc];
    s32 flags;          /* 0x0c */
    u8 pad_10[8];
    s32 count;          /* 0x18 */
    s32 points;         /* 0x1c: quad[count] */
    u8 pad_20[4];
    s32 segments;       /* 0x24: Segment[count - 1] */
    u8 pad_28[0x38];
    s32 tangent_count;  /* 0x60 */
    s32 tangents;       /* 0x64: quad[tangent_count], two for each inner point */
    s32 original;       /* 0x68: the path this one was copied from, or 0 */
} Path;

#define QUADS(address) ((ps2_u128 *)PS2_PTR(address))
#define SEGMENTS(self) ((const Segment *)PS2_PTR((self)->segments))

/* An array of vectors; their constructor does nothing. */
static __inline__ ps2_u128 *new_vectors(s32 count) {
    ps2_u128 *v = (ps2_u128 *)av1_fn_0021d208(count * 16);
    s32 i;

    for (i = count - 1; i != -1; i--) {
    }
    return v;
}

static __inline__ ps2_u128 with_x(ps2_u128 v, f32 f) {
    PS2_VU0J_SETI_K(x, v, f);
    return v;
}
static __inline__ ps2_u128 with_y(ps2_u128 v, f32 f) {
    PS2_VU0J_SETI_K(y, v, f);
    return v;
}
static __inline__ ps2_u128 with_z(ps2_u128 v, f32 f) {
    PS2_VU0J_SETI_K(z, v, f);
    return v;
}

static __inline__ ps2_u128 vec_random(f32 low, f32 high) {
    ps2_u128 v;
#if !defined(__mips__)
    v = (ps2_u128){0};   /* retail leaves lane w unset */
#endif
    v = with_x(v, av1_fn_002c5f90(av1_g_0042cdf0, low, high));
    v = with_y(v, av1_fn_002c5f90(av1_g_0042cdf0, low, high));
    v = with_z(v, av1_fn_002c5f90(av1_g_0042cdf0, low, high));
    return v;
}

static __inline__ s32 segment_count(const Path *self) {
    return self->count - 1;
}

/* The segments before and after a point, wrapping round. */
static __inline__ s32 segment_before(const Path *self, s32 i) {
    s32 before = i - 1;
    s32 last = segment_count(self) - 1;
    if (before < 0) {
        before = last;
    }
    return before;
}

static __inline__ s32 segment_after(const Path *self, s32 i) {
    return i != segment_count(self) ? i : 0;
}

static __inline__ s32 point_count(const Path *self) {
    return self->count;
}

/* to = from + by. */
static __inline__ void vec_move(ps2_u128 *to, const ps2_u128 *from, const ps2_u128 *by) {
    ps2_u128 r;
    PS2_VU0J_V3(add, xyzw, r, *from, *by);
    *to = r;
}

/* Moves every point of a path, with its tangents, by a small random amount. */
void func_002D5F10(Path *self) {
    const ps2_u128 *points;
    const ps2_u128 *tangents;
    s32 i;

    if (self->original != 0) {
        const Path *original = (const Path *)PS2_PTR(self->original);
        points = QUADS(original->points);
        tangents = QUADS(original->tangents);
    } else {
        points = QUADS(self->points);
        tangents = QUADS(self->tangents);
    }
    if (!(self->flags & PATH_OWNS_POINTS)) {
        self->points = (s32)PS2_ADDR(new_vectors(self->count));
        self->flags |= PATH_OWNS_POINTS;
    }
    if (!(self->flags & PATH_OWNS_TANGENTS)) {
        self->tangents = (s32)PS2_ADDR(new_vectors(self->tangent_count));
        self->flags |= PATH_OWNS_TANGENTS;
    }

    for (i = 0; i < point_count(self); i++) {
        f32 limit = 1.0f;
        s32 before = segment_before(self, i);
        s32 after = segment_after(self, i);
        f32 reach = SEGMENTS(self)[after].length;
        f32 other = SEGMENTS(self)[before].length;
        ps2_u128 shift;

        PS2_FPU_MIN_S(reach, reach, other);
        reach *= 0.125f;
        PS2_FPU_MIN_S(reach, reach, limit);
        shift = vec_random(-reach, reach);
        vec_move(&QUADS(self->points)[i], &points[i], &shift);
        if (i == 0) {
            vec_move(&QUADS(self->tangents)[0], &tangents[0], &shift);
            if (av1_fn_002d27d8(self)) {
                vec_move(&QUADS(self->tangents)[self->tangent_count - 1], &tangents[self->tangent_count - 1], &shift);
            }
        } else if (!av1_fn_002d27d8(self) && i == self->count - 1) {
            vec_move(&QUADS(self->tangents)[self->tangent_count - 1], &tangents[self->tangent_count - 1], &shift);
        } else {
            s32 at = i * 2 - 1;
            vec_move(&QUADS(self->tangents)[at], &tangents[at], &shift);
            at++;
            vec_move(&QUADS(self->tangents)[at], &tangents[at], &shift);
        }
    }
}
