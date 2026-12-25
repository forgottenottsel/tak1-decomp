#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
#include "ps2_new.h"

extern "C" {
extern s32 av1_fn_00384098(void); /* rand */
extern const f32 av1_g_0042b844; /* 2 pi */
}

struct Vector3 {
    f32 x, y, z;
    Vector3() {}
    Vector3 assign(const struct Quad &q);
};

struct Vector2 {
    f32 x, y;
    Vector2() {}
    void set_x(f32 a);
    void set_y(f32 a);
};

static __inline__ f32 lane_x(ps2_u128 q) { f32 f; PS2_MMI_W0_F(f, q); return f; }
static __inline__ f32 lane_y(ps2_u128 q) { f32 f; PS2_MMI_PROT3W_W1_NV(f, q); return f; }
static __inline__ f32 lane_z(ps2_u128 q) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, q); return f; }


static __inline__ ps2_u128 from_f32(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

struct Quad {
    ps2_u128 q;
    Quad() {}
    Quad(f32 x, f32 y, f32 z) {
        ps2_u128 v;
        PS2_MMI_PEXTLW_NV(v, z, x);
        q = v;
        PS2_MMI_PEXTLW_NV(v, y, q);
        q = v;
    }
    void set(f32 x, f32 y, f32 z, f32 w) {
        ps2_u128 v = q;
        PS2_VU0J_SETI_K(x, v, x);
        PS2_VU0J_SETI_K(y, v, y);
        PS2_VU0J_SETI_K(z, v, z);
        PS2_VU0J_SETI_W(v, w);
        q = v;
    }
};

__inline__ Vector3 Vector3::assign(const Quad &q) {
    x = lane_x(q.q);
    y = lane_y(q.q);
    z = lane_z(q.q);
    return *this;
}

typedef struct {
    f32 u, v;
} Uv;

static __inline__ Uv make_uv(f32 u, f32 v) {
    Uv out;
    out.u = u;
    out.v = v;
    return out;
}

struct Point {
    s32 springs[2];
    s32 normals[2]; /* Vector3 * : the normals of the vertices at this point */
    u8 unused_10[0x40];
    Quad position;
    Uv uv[6];
    Quad rotation;
    Vector2 wave[6];
    u8 unused_d0[0x10];
    f32 velocity[4];

    /* Points every normal the same way. */
    void face(Quad direction) {
        for (s32 i = 0; i < 2; i++) {
            Vector3 *normal = (Vector3 *)PS2_PTR(normals[i]);
            if (normal) normal->assign(direction);
        }
    }
    void add_normal(s32 normal) {
        s32 i = 0;
        do {
            if (!normals[i]) {
                normals[i] = normal;
                break;
            }
        } while (++i < 2);
    }
};

typedef struct {
    ps2_u128 unused_00[2];
    u8 unused_20[8];
    Vector2 scale;
    u8 unused_30[0x30];
} Tile;

typedef struct {
    u8 unused_00[0x94];
    s32 points; /* Point * */
    s32 columns;
    s32 rows;
    f32 step_x;
    f32 step_y;
    u8 unused_a8[0x2c];
    u8 pinned;
    u8 unused_d5[0x4f];
    s32 layer_count;
    u8 unused_128[8];
    Tile tiles[6];
    u8 unused_370[0x20];
    u8 dynamic;
    u8 unused_391[3];
    s32 normals; /* Vector3 * */
} Cloth;

/* A random number in [0, 1]. */
static __inline__ f32 random_unit(void) { return (f32)(av1_fn_00384098() & 0xffff) * (1.0f / 65535.0f); }

__inline__ void Vector2::set_x(f32 a) { x = a; }
__inline__ void Vector2::set_y(f32 a) { y = a; }

/* Lays the points of a cloth out flat, each with a random rotation and wave phase, and sets their texture coordinates. */
extern "C" void func_00265398(Cloth *self) {
    Quad up(0.0f, 0.0f, 1.0f);
    s32 count;
    Quad position;
#if !defined(__mips__)
    count = 0;
    position = up;
#endif

    if (self->dynamic && !self->pinned) {
        self->normals = PS2_ADDR(PS2_NEW Vector3[self->columns * self->rows]);
        count = 0;
    }
    for (s32 row = 0; row < self->rows; row++) {
        for (s32 column = 0; column < self->columns; column++) {
            Point *point = (Point *)PS2_PTR(self->points) + (row * self->columns + column);

            position.set((f32)column * self->step_x, (f32)row * self->step_y, 0.0f, 0.0f);
            point->position = position;
            {
                f32 x = random_unit() * av1_g_0042b844;
                f32 y = random_unit() * av1_g_0042b844;
                f32 z = random_unit() * av1_g_0042b844;
                point->velocity[0] = 0.0f;
                point->velocity[1] = 0.0f;
                point->velocity[2] = 0.0f;
                point->velocity[3] = 0.0f;
                point->rotation.q = from_f32(x, y, z);
            }
            for (s32 i = 0; i < self->layer_count; i++) {
                point->uv[i] = make_uv((f32)column / (f32)(self->columns - 1) * self->tiles[i].scale.x - self->tiles[i].scale.x * 0.5f,
                                       (f32)row / (f32)(self->rows - 1) * self->tiles[i].scale.y - self->tiles[i].scale.y * 0.5f);
                point->wave[i].set_x(random_unit() * av1_g_0042b844);
                point->wave[i].set_y(random_unit() * av1_g_0042b844);
            }
            if (self->dynamic && !self->pinned) {
                point->add_normal(PS2_ADDR((Vector3 *)PS2_PTR(self->normals) + count++));
                point->face(up);
            }
        }
    }
}
