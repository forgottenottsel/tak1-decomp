#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002ab5b0(void); /* opens a block of vertices */
extern void av1_fn_002ab628(void); /* closes it */
extern s32 av1_fn_002a7d68(void *self); /* where a spinning particle is now */
extern f32 av1_fn_0037cdc8(f32 y, f32 x); /* atan2f */
extern u8 av1_g_00440d10[];
extern f32 av1_g_0042b840; /* pi */

/* A number of which the lowest byte can hold something else. */
typedef union { f32 f; u32 u; } Number;
typedef struct { Number x, y, z; } Vec3;

typedef struct {
    u8 pad_00[0x54];
    u32 drawing;            /* 0x54 */
} Kind;

typedef struct {
    s32 pad_00;
    s32 flags;              /* 0x04 */
    s32 pad_08;
    s32 kind;               /* 0x0c */
    Vec3 position;          /* 0x10 */
    Vec3 angles;            /* 0x1c */
    u8 pad_28[0x10];
    Vec3 axis;              /* 0x38 */
    u8 pad_44[0x20];
    Vec3 direction;         /* 0x64 */
    u8 pad_70[0x10];
    f32 spin;               /* 0x80 */
    u8 pad_84[0xc];
    Number width;           /* 0x90 */
    Number height;          /* 0x94 */
    u8 pad_98[8];
    u8 colour[4];           /* 0xa0 */
} Particle;

/* What the vector unit program gets for a particle: numbers with a byte of colour or flags in each. */
typedef struct {
    u32 width_red;
    u32 x_green;
    u32 height_blue;
    u32 y_alpha;
    u32 z;
    u32 turn_x;
    u32 turn_y_flags;
    u32 turn_z;
} Sprite;

/* Packet that is being built, and the vertices collected for it. */
typedef struct {
    u8 pad_000[0x108];
    s32 next;               /* 0x108: where the next sprite goes */
    s32 address;            /* 0x10c: in the vector unit's memory */
    s32 count;              /* 0x110: quadwords in the block */
} Packet;

#define PACKET ((Packet *)(void *)av1_g_00440d10)
#define KIND(p) ((const Kind *)PS2_PTR((p)->kind))

enum { SPRITES_PER_BLOCK = 126, FIRST_ADDRESS = 5 };
enum { ALONG_AXIS = 0x2, HAS_ANGLES = 0x4, ALONG_DIRECTION = 0x100000 };
enum { DRAW_LIT = 0x800 };
enum { SPRITE_LIT = 0x4, SPRITE_DIRECTED = 0x8, SPRITE_TURNED = 0x10 };

static __inline__ u32 bits(f32 value) {
    Number n;
    n.f = value;
    return n.u;
}
static __inline__ u32 rounded(u32 number) {
    return number & ~0xffU;
}

static __inline__ f32 height(const Vec3 *v) {
    return v->y.f;
}
static __inline__ f32 pitch(const Vec3 *v) {
    f32 level;
    PS2_FPU_SQRT_S(level, v->x.f * v->x.f + v->z.f * v->z.f);
    return av1_fn_0037cdc8(level, height(v));
}
static __inline__ f32 yaw(const Vec3 *v) {
    return av1_fn_0037cdc8(v->x.f, v->z.f);
}

/* Adds a particle to the block of sprites for the vector unit. Returns how many sprites that is. */
s32 func_002AB6C0(Particle *self, s32 drawing, s32 *count, s32 page) {
    const Vec3 *place;
    u32 width_red, x_green, height_blue, y_alpha, z, turn_x, turn_y_flags, turn_z;
    u32 flags;
    Sprite *sprite;

    if (PACKET->next == 0) {
        PACKET->address = FIRST_ADDRESS;
        av1_fn_002ab5b0();
        *count = 1;
    } else if (*count >= SPRITES_PER_BLOCK) {
        av1_fn_002ab628();
        *count = 1;
        av1_fn_002ab5b0();
    } else {
        (*count)++;
    }
    PACKET->count += 2;

    place = self->spin == 0.0f ? &self->position : (const Vec3 *)PS2_PTR(av1_fn_002a7d68(self));
    flags = (KIND(self)->drawing >> 22) & 3;
    if (drawing & DRAW_LIT) flags |= SPRITE_LIT;
    flags |= page << 5;
    width_red = rounded(self->width.u) | self->colour[0];
    x_green = rounded(place->x.u) | self->colour[1];
    height_blue = rounded(self->height.u) | self->colour[2];
    y_alpha = rounded(place->y.u) | self->colour[3];
    z = rounded(place->z.u);
    if (self->flags & HAS_ANGLES) {
        const Vec3 *angles = &self->angles;
        flags |= SPRITE_TURNED;
        turn_x = rounded(angles->x.u);
        turn_y_flags = rounded(angles->y.u) | flags;
        turn_z = angles->z.u;
    } else if (self->flags & ALONG_DIRECTION) {
        f32 angle;
        flags |= SPRITE_DIRECTED;
        angle = pitch(&self->direction);
        if (height(&self->direction) >= 0.0f) {
            turn_x = rounded(bits(angle));
            turn_z = 0;
        } else {
            turn_x = rounded(bits(angle - av1_g_0042b840));
            turn_z = bits(av1_g_0042b840);
        }
        turn_y_flags = rounded(bits(yaw(&self->direction))) | flags;
    } else if (self->flags & ALONG_AXIS) {
        const Vec3 *axis = &self->axis;
        flags |= SPRITE_DIRECTED;
        turn_x = rounded(axis->x.u);
        turn_y_flags = rounded(axis->y.u) | flags;
        turn_z = axis->z.u;
    } else {
        turn_x = 0;
        turn_y_flags = flags;
        turn_z = 0;
    }

    sprite = (Sprite *)PS2_PTR(PACKET->next);
    sprite->width_red = width_red;
    sprite->x_green = x_green;
    sprite->height_blue = height_blue;
    sprite->y_alpha = y_alpha;
    sprite->z = z;
    sprite->turn_x = turn_x;
    sprite->turn_y_flags = turn_y_flags;
    sprite->turn_z = turn_z;
    PACKET->next = PS2_ADDR(sprite + 1);
    return 1;
}
