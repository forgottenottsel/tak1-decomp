/* Built with -fno-regmove, as its neighbours 0x154e40 and 0x159460 (the lane setters keep a copy there). */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define PUSH_STRENGTH 1.5f

enum { MOVE_PUNCH = 5, MOVE_SPIN = 12, MOVE_SLAM = 21, MOVE_CRUSH = 25 };
enum { STATE_CHARGE = 0x21 };
enum { OBJECT_BOULDER = 4, OBJECT_ROLLER = 12, OBJECT_SWITCH = 0x83 };
enum { HIT_WEAK = 2, HIT_LAST = 4 };

typedef struct { f32 m[9]; } Basis;
typedef struct { s32 kind; } Move;
typedef struct { s32 move; } Attack;
typedef struct {
    u8 pad000[0x1a4];
    s32 is_rolling;          /* 0x1a4 */
    u8 pad1a8[0x170];
    s32 state;               /* 0x318 */
    u8 pad31c[4];
    s32 last_state;          /* 0x320 */
} Rider;

typedef struct {
    u32 type;                /* 0x0000 */
    u8 pad0004[0xc];
    u32 kind_flags;          /* 0x0010 */
    u8 pad0014[0x3c];
    Basis basis;             /* 0x0050 */
    u8 pad0074[0xc];
    ps2_u128 velocity;       /* 0x0080 */
    u8 pad0090[0x170];
    u8 target[0x24];         /* 0x0200 */
    s8 name[0x44];           /* 0x0224 */
    s32 object;              /* 0x0268 */
    u8 pad026c[0x1b8];
    s32 attack;              /* 0x0424 */
    u8 pad0428[0x12c];
    f32 speed;               /* 0x0554 */
    u8 pad0558[0x38f0];
    s32 rider;               /* 0x3e48 */
} Actor;

typedef struct {
    u8 pad000[0x224];
    s8 name[0x3a8];          /* 0x224 */
    u8 has_pieces;           /* 0x5cc */
    u8 pad5cd;
    u8 breaks_by_charge;     /* 0x5ce */
    u8 breaks_by_boulder;    /* 0x5cf */
    u8 pad5d0[2];
    u8 breaks_by_hit;        /* 0x5d2 */
    u8 breaks_by_power;      /* 0x5d3 */
    u8 falls_over;           /* 0x5d4 */
    u8 pad5d5[0x3f];
    s32 hits_left;           /* 0x614 */
} Crate;

extern "C" {
extern s32 av1_fn_00385298(const s8 *a, const s8 *b);
extern u32 av1_g_0042c6e8[2];   /* flag of loose objects */
/* A class is an id under a mask: type[0] is the id, type[1] the mask. */
extern u32 av1_g_0042c800[2];   /* everything that can touch a crate */
extern u32 av1_g_0042c860[2];   /* the players */
extern u32 av1_g_0042c890[2];   /* the weapons */
extern const s8 av1_g_003f3b20[];   /* "spawn generator exp" */
extern u8 av1_g_004442a8[];         /* sends messages */
extern void av1_fn_00155c30(void *self);
extern void av1_fn_00155f08(void *self, const ps2_u128 *push);
extern void av1_fn_001567e0(void *self);
extern void av1_fn_00156ce8(void *self, s32 hit, const ps2_u128 *push);
extern void av1_fn_002c3920(void *sender, u32 message, s32 a2, void *from, void *target);
extern void av1_fn_002c3a80(void *sender, u32 message, s32 a2, void *from, void *to);
extern void av1_fn_0032ef68(void *to, u32 message, s32 a2, void *from);
}

static __inline__ f32 lane_x(ps2_u128 v) { f32 x; PS2_MMI_W0_F(x, v); return x; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

/* From the axes of a basis to the world. */
static __inline__ ps2_u128 to_world(const f32 *m, ps2_u128 v) {
    f32 x = lane_x(v), y = lane_y(v), z = lane_z(v);
    return vector(x * m[0] + y * m[3] + z * m[6],
                  x * m[1] + y * m[4] + z * m[7],
                  x * m[2] + y * m[5] + z * m[8]);
}

static __inline__ const f32 *basis_of(const Actor *actor) { return actor->basis.m; }
static __inline__ ps2_u128 ground_square(ps2_u128 v) {
    ps2_u128 n;
    PS2_VU0J_V3(mul, xyzw, v, v, v);
    PS2_VU0J_VBC(add, z, x, n, v, v);
    return n;
}
static __inline__ ps2_u128 square_root(ps2_u128 n) {
    ps2_u128 r;
    f32 f = lane_x(n);
    PS2_FPU_SQRT_S(f, f);
    PS2_FPU_MFC1_Q(r, f);
    return r;
}
static __inline__ f32 length_on_ground(ps2_u128 v) { return lane_x(square_root(ground_square(v))); }
static __inline__ ps2_u128 zero_vector(void) { ps2_u128 v; PS2_VU0J_VF0_VF0(sub, xyzw, v); return v; }
static __inline__ void set_y(ps2_u128 *v, f32 y) {
    ps2_u128 r = *v;
    PS2_VU0J_SETI_K(y, r, y);
    *v = r;
}

static __inline__ bool is_a(const Actor *actor, const u32 *type) { return (actor->type & type[1]) == type[0]; }
static __inline__ bool is_charge(s32 state) { return state == STATE_CHARGE; }
static __inline__ bool is_charging(const Rider *rider) {
    return is_charge(rider->state) || is_charge(rider->last_state) || rider->is_rolling != 0;
}
static __inline__ void tell(Crate *self, Actor *other) {
    av1_fn_002c3920(av1_g_004442a8, 0x20040, 0, self, other != 0 ? other->target : 0);
}
static __inline__ s32 move_of(const Actor *actor) {
    return ((const Move *)PS2_PTR(((const Attack *)PS2_PTR(actor->attack))->move))->kind;
}

/* Something has touched the crate: breaks it, pushes its pieces or tells the other that it is in the way. */
extern "C" void func_00155040(Crate *self, Actor *other) {
    if (!is_a(other, av1_g_0042c800)) return;
    if (is_a(other, av1_g_0042c890)) {
        ps2_u128 push;
        switch (move_of(other)) {
        case MOVE_PUNCH:
        case MOVE_SPIN:
        case MOVE_SLAM:
            if (self->breaks_by_power) {
                ps2_u128 none;
                PS2_MMI_ZERO_NV(none);
                av1_fn_00155f08(self, &none);
            }
            break;
        case MOVE_CRUSH:
            av1_fn_001567e0(self);
            break;
        default:
            if (!self->breaks_by_hit) break;
            push = zero_vector();
            set_y(&push, -1.0f);
            if (--self->hits_left <= 0) {
                if (self->has_pieces) av1_fn_00156ce8(self, HIT_LAST, &push);
                av1_fn_00155f08(self, &push);
            } else {
                if (self->has_pieces) av1_fn_00156ce8(self, HIT_WEAK, &push);
                if (av1_fn_00385298(self->name, av1_g_003f3b20) == 0) av1_fn_0032ef68(self, 0x200f2, 0, self);
            }
            break;
        }
    } else if (is_a(other, av1_g_0042c860)) {
        if (self->falls_over) {
            av1_fn_00155c30(self);
        } else if (self->breaks_by_charge) {
            bool charging = is_charging((const Rider *)PS2_PTR(other->rider));
            if (charging) {
                ps2_u128 push;
                push = vector(0.0f, 0.0f, length_on_ground(other->velocity) * PUSH_STRENGTH);
                push = to_world(basis_of(other), push);
                av1_fn_00155f08(self, &push);
            }
        }
    } else if (other->kind_flags & av1_g_0042c6e8[0]) {
        if (other->object == OBJECT_ROLLER) {
            if (self->breaks_by_charge) {
                tell(self, other);
                if (other->speed >= 3.0f) {
                    ps2_u128 push;
                    push = vector(0.0f, 0.0f, other->speed * PUSH_STRENGTH);
                    push = to_world(basis_of(other), push);
                    av1_fn_00155f08(self, &push);
                }
            }
        } else if (other->object == OBJECT_BOULDER) {
            if (self->breaks_by_boulder) {
                ps2_u128 push;
                tell(self, other);
                push = vector(0.0f, 0.0f, other->speed * PUSH_STRENGTH);
                push = to_world(basis_of(other), push);
                av1_fn_00155f08(self, &push);
            } else {
                tell(self, other);
            }
        }
    } else if (other->object == OBJECT_SWITCH) {
        av1_fn_002c3a80(av1_g_004442a8, 0x2000d, 0, self, other);
    }
}
