#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

struct Vector3 {
    f32 x, y, z;
    Vector3() {}
    Vector3 set_position(const struct Quad &q);
    Vector3 set_normal(const struct Quad &q);
};

struct Vector2 {
    f32 x, y;
    Vector2() {}
};

static __inline__ f32 lane_x(ps2_u128 q) { f32 f; PS2_MMI_W0_F(f, q); return f; }
static __inline__ f32 lane_y(ps2_u128 q) { f32 f; PS2_MMI_PROT3W_W1_NV(f, q); return f; }
static __inline__ f32 lane_z(ps2_u128 q) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, q); return f; }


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

__inline__ Vector3 Vector3::set_normal(const Quad &q) {
    x = lane_x(q.q);
    y = lane_y(q.q);
    z = lane_z(q.q);
    return *this;
}

__inline__ Vector3 Vector3::set_position(const Quad &q) {
    PS2_MMI_SW_W0(&x, q.q);
    y = lane_y(q.q);
    z = lane_z(q.q);
    return *this;
}

typedef struct {
    f32 u, v;
} Uv;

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
            if (normal) normal->set_normal(direction);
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
    u8 unused_00[0x28];
    s32 data;   /* 0x28: the vertices */
    s32 stride; /* 0x2c: bytes in one */
} Vertices;

typedef struct {
    u8 unused_00[0x94];
    s32 points;   /* 0x94: Point * */
    s32 columns;  /* 0x98 */
    s32 rows;     /* 0x9c */
    f32 step_x;   /* 0xa0 */
    f32 step_y;   /* 0xa4 */
    u8 unused_a8[8];
    s32 vertices; /* 0xb0: Vertices * */
    u8 unused_b4[0x20];
    u8 two_sided; /* 0xd4 */
} Cloth;

/* The position of a vertex. */
static __inline__ Vector3 *vertex_at(const Vertices *vertices, s32 index) {
    return (Vector3 *)PS2_PTR(vertices->data + vertices->stride * index);
}

/* Address of the normal, which follows the position in a vertex. */
static __inline__ s32 normal_at(const Vertices *vertices, s32 index) {
    s32 offset = vertices->stride * index + (s32)sizeof(Vector3);
    return vertices->data + offset;
}

/* Lays columns 'first' and 'second' of a cloth out flat. */
extern "C" s32 func_00264C98(Cloth *self, s32 first, s32 second) {
    Quad up(0.0f, 0.0f, 1.0f);
    Quad position;
    Quad other;
#if !defined(__mips__)
    position = up;
    other = up;
#endif

    for (s32 row = 0; row < self->rows; row++) {
        Point *a = (Point *)PS2_PTR(self->points) + (first + row * self->columns);
        Point *b = (Point *)PS2_PTR(self->points) + (second + row * self->columns);

        position.set((f32)first * self->step_x, (f32)row * self->step_y, 0.0f, 0.0f);
        vertex_at((const Vertices *)PS2_PTR(self->vertices), row * self->columns + first)->set_position(position);
        other.set((f32)second * self->step_x, (f32)row * self->step_y, 0.0f, 0.0f);
        vertex_at((const Vertices *)PS2_PTR(self->vertices), row * self->columns + second)->set_position(other);
        if (self->two_sided) {
            a->add_normal(normal_at((const Vertices *)PS2_PTR(self->vertices), row * self->columns + first));
            b->add_normal(normal_at((const Vertices *)PS2_PTR(self->vertices), row * self->columns + second));
            a->face(up);
            b->face(up);
        }
    }
    return 1;
}
