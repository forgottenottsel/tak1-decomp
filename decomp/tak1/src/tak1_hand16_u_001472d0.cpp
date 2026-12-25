#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern void av1_fn_0014eea8(void *self, void *owner, s32 a2, s32 a3); /* sets up any weapon */
extern s32 av1_fn_002db8b8(s32 trail);
extern u32 av1_g_0042c678[2]; /* bits that say what a thing may hit */
extern u32 av1_g_0042c6e0[2];
extern u32 av1_g_0042c708[2];
extern u32 av1_g_0042c740[2];
extern f32 av1_g_0043f9c4[]; /* the time */
}

typedef struct {
    ps2_u128 xyzw;
} Vector;

typedef struct {
    u8 pad_0000[0x14];
    u32 ignores;
    u8 pad_0018[0x4];
    u32 hits;
    u8 pad_0020[0x8];
    s32 owner;
    u8 pad_002c[0x14];
    Vector position;
    u8 pad_0050[0x6c];
    s32 trail;
    u8 pad_00c0[0x364];
    s32 weapon;
    u8 pad_0428[0x8];
    f32 end_time;
    f32 start_time;
    f32 word_438;
    s32 settings;
    u8 pad_0440[0x4];
    s32 target;
    u8 pad_0448[0x8];
    u8 flag_450;
    u8 pad_0451[0x5f];
    Vector start;
    u8 pad_04c0[0x20];
    u32 can_hit;
    u8 flag_4e4;
    u8 pad_04e5[0x3];
    s32 word_4e8;
    u8 pad_04ec[0x4];
    Vector velocity;
    u8 pad_0500[0x34];
    f32 word_534;
    u8 pad_0538[0x2c];
    u8 flag_564;
    u8 flag_565;
    u8 flag_566;
    u8 flag_567;
} Shot;

typedef struct {
    f32 life;
} ShotSettings;

typedef struct {
    s32 kind;
} Weapon;

typedef struct {
    s32 number;
} Kind;

static __inline__ void clear_vector(Vector *vector) {
    ps2_u128 zero;
    PS2_MMI_ZERO_NV(zero);
    vector->xyzw = zero;
}

static __inline__ void set_flag_566(Shot *self, u8 on) { self->flag_566 = on; }

/* A set of bits. */
class Mask {
public:
    u32 bits;
    Mask(u32 bits_) : bits(bits_) {}
    Mask(const Mask &other) : bits(other.bits) {}
    Mask operator|(const Mask &other) const { Mask both(bits | other.bits); return both; }
    Mask operator~() const { Mask rest(~bits); return rest; }
};

static inline const Mask &mask_of(const u32 *bits) { return *(const Mask *)(const void *)bits; }

extern "C" {
/* Sets up a shot that has just been fired: when it ends, where it starts and what it may hit. */
void func_001472D0(Shot *self, void *owner, s32 a2, s32 settings, s32 a4, s32 target, const Vector *position) {
    f32 now;
    av1_fn_0014eea8(self, owner, a2, a4);
    self->settings = settings;
    now = av1_g_0043f9c4[0];
    self->start_time = now;
    if (settings) self->end_time = now + ((const ShotSettings *)PS2_PTR(settings))->life;
    else self->end_time = 0.0f;
    self->word_438 = 0.0f;
    self->owner = self->target = target;
    self->flag_450 = 0;
    self->start = self->position = *position;
    clear_vector(&self->velocity);
    self->flag_4e4 = 1;
    set_flag_566(self, 1);
    self->word_4e8 = 0;
    self->word_534 = 0.0f;
    self->flag_564 = 0;
    self->flag_565 = 0;
    self->flag_567 = 0;
    if (self->trail) (void)av1_fn_002db8b8(self->trail);
    self->ignores = (~(mask_of(av1_g_0042c708) | mask_of(av1_g_0042c6e0))).bits;
    switch (((const Kind *)PS2_PTR(((const Weapon *)PS2_PTR(self->weapon))->kind))->number) {
    case 0x35:
    case 0x36:
        self->can_hit = (mask_of(av1_g_0042c678) | mask_of(av1_g_0042c6e0) | mask_of(av1_g_0042c740)).bits;
        break;
    default:
        self->can_hit = av1_g_0042c740[0];
        break;
    }
    self->hits = self->can_hit;
}
}
