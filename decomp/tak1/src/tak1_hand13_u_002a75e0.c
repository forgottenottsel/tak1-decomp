#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;

/* An effect the projectile shows on some occasion: from its first word on, whether and how. */
typedef struct {
    u16 effect;
    u8 flags;
    u8 speed;           /* 255 is four times the projectile's own speed */
} EffectSlot;

typedef struct {
    u8 pad000[0x152];
    u16 slot_count;     /* 0x152 */
    u8 pad154[2];
    EffectSlot slots[1]; /* 0x156 */
} Definition;

enum { IN_USE = 0x01, MOTION = 0xc0, BOUNCES = 0x40, STAYS = 0x80, FOLLOWS = 0xc0 };
enum { STATIONARY = 0x10000 };

typedef struct {
    s32 pad00[2];
    s32 owner;          /* 0x08 */
    s32 definition;     /* 0x0c */
    Vec3 position;      /* 0x10 */
    Vec3 velocity;      /* 0x1c */
    u8 pad28[0x2c];
    f32 red;            /* 0x54 */
    f32 green;          /* 0x58 */
    f32 blue;           /* 0x5c */
    u8 pad60[0x20];
    f32 spin;           /* 0x80 */
} Projectile;

#define DEFINITION(self) ((const Definition *)PS2_PTR((self)->definition))

extern s32 av1_fn_002a2f68(s32 owner, s32 effect, const void *place, const void *direction, const void *speed, s32, s32, s32 flags,
                           s32, s32, s32, f32, f32 red, f32 green, f32 blue);
extern s32 av1_fn_002a7540(void *direction, ps2_u128 normal);
extern void *av1_fn_002a7d68(void *self);

static __inline__ void set(Vec3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}
static __inline__ f32 sum(const Vec3 *v) { return v->x + v->y + v->z; }
static __inline__ const Vec3 *squared(Vec3 *r, const Vec3 *v) {
    set(r, v->x * v->x, v->y * v->y, v->z * v->z);
    return r;
}
static __inline__ f32 length(const Vec3 *v) {
    Vec3 sq;
    f32 r;
    PS2_FPU_SQRT_S(r, sum(squared(&sq, v)));
    return r;
}
static __inline__ u32 exponent(f32 x) {
    union { f32 f; u32 u; } b;
    b.f = x;
    return (b.u >> 23) & 0xff;
}
static __inline__ u8 division_overflows(f32 num, f32 den) {
    u32 e = exponent(den);
    if (e != 0) return !(exponent(num) < e + 0x7f);
    return 1;
}
static __inline__ Vec3 scale(Vec3 *v, f32 by) {
    Vec3 r;
    set(&r, v->x * by, v->y * by, v->z * by);
    *v = r;
    return *v;
}
static __inline__ void normalize(Vec3 *v) {
    f32 len = length(v);
    if (!division_overflows(1.0f, len)) scale(v, 1.0f / len);
}
static __inline__ Vec3 negate(Vec3 *v) {
    Vec3 r;
    set(&r, -v->x, -v->y, -v->z);
    *v = r;
    return *v;
}

/* Shows the effect of one slot at `place`, or where the projectile is. It can fly on, bounce off `normal` or stay. */
void func_002A75E0(Projectile *self, s32 slot, const void *place, const ps2_u128 *normal) {
    if (slot < DEFINITION(self)->slot_count && (DEFINITION(self)->slots[slot].flags & IN_USE)) {
        Vec3 direction, *heading;
        f32 speed, *pace;
        s32 flags;

        if (!place) place = self->spin == 0.0f ? &self->position : av1_fn_002a7d68(self);
        heading = 0;
        pace = 0;
        flags = 0;
        switch (DEFINITION(self)->slots[slot].flags & MOTION) {
        case STAYS:
            flags = STATIONARY;
            break;
        case BOUNCES:
        case FOLLOWS: {
            f32 factor;
            direction = self->velocity;
            normalize(&direction);
            heading = &direction;
            speed = length(&self->velocity);
            pace = &speed;
            factor = DEFINITION(self)->slots[slot].speed * (4.0f / 255.0f);
            switch (DEFINITION(self)->slots[slot].flags & MOTION) {
            case BOUNCES:
                if (normal) av1_fn_002a7540(heading, *normal);
                else negate(heading);
                speed *= factor;
                break;
            case FOLLOWS:
                speed *= factor;
                break;
            }
            break;
        }
        case 0:
            break;
        }
        av1_fn_002a2f68(self->owner, DEFINITION(self)->slots[slot].effect, place, heading, pace, 0, 0, flags, -1, 0, 0,
                        0.0f, self->red, self->green, self->blue);
    }
}
