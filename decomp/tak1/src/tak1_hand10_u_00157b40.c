#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern const char av1_g_00421b80[];
extern const char av1_g_00422398[];
extern const char av1_g_004223a0[];
extern const char av1_g_004224c8[];
extern const char av1_g_004225d0[];
extern const char av1_g_00422620[];
extern const char av1_g_00422768[];
extern const char av1_g_00422778[];
extern const char av1_g_00422f30[];
extern const char av1_g_00423330[];
extern const char av1_g_00423338[];
extern const char av1_g_00423348[];
extern const char av1_g_00423358[];
extern const char av1_g_00423368[];
extern const char av1_g_00423378[];
extern const char av1_g_00423388[];
extern s32 av1_gp_0042c6a8;
extern s32 av1_gp_00421f38;
extern s32 av1_fn_0030d978(s32 self);
extern s32 av1_fn_00385298(const char *a, const char *b);
extern s32 av1_fn_00385390(const char *a, const char *b, u32 count);
extern void av1_fn_00158400(s32 self, s32 kind);
extern void av1_fn_00158420(s32 self, s32 kind);
extern s32 av1_fn_002dcd88(s32 self, const char *name, void *out);

typedef struct {
    u8 pad000[0x10];
    s32 flags;         /* 0x010 */
    u8 pad014[0x210];
    char name[0x343];  /* 0x224 */
    u8 can_carry;      /* 0x567 */
    u8 pad568[0xe8];
    s32 slots;         /* 0x650 */
    u8 pad654[0x100];
    s32 mode;          /* 0x754 */
    u8 field758;       /* 0x758 */
    u8 one_shot;       /* 0x759 */
    u8 pad75a[7];
    u8 field761;       /* 0x761 */
    u8 pad762[0xe];
    ps2_u128 offset;   /* 0x770 */
    u8 field780;       /* 0x780 */
    u8 pad781[3];
    s32 effect;        /* 0x784 */
    u8 pad788[0x18];
    u8 handle[4];      /* 0x7a0 */
} Trigger;

static __inline__ s32 is_named(const Trigger *self, const char *text) { return av1_fn_00385298(self->name, text) == 0; }
static __inline__ s32 name_starts(const Trigger *self, const char *text, u32 count) { return av1_fn_00385390(self->name, text, count) == 0; }

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

/* Makes the trigger react to one kind of actor. */
static __inline__ void watch(Trigger *self, s32 kind) {
    av1_fn_00158400(PS2_ADDR(self), kind);
    av1_fn_00158420(PS2_ADDR(self), kind);
}

/* Set-up: picks the trigger's mode, and what it reacts to, from its name. */
s32 func_00157B40(Trigger *self) {
    if (av1_fn_0030d978(PS2_ADDR(self)) == 0) return 0;
    self->flags |= av1_gp_0042c6a8;
    self->slots = av1_gp_00421f38 + 0x20;
    self->field761 = 0;
    self->field758 = 0;
    self->one_shot = 0;
    self->field780 = 0;
    self->offset = vec_make(0, 0, 0);
    if (is_named(self, av1_g_00423330)) self->mode = 1;
    if (is_named(self, av1_g_00423338)) {
        self->can_carry = 0;
        self->mode = 1;
    }
    if (is_named(self, av1_g_00422768) || is_named(self, av1_g_00422778)) {
        self->mode = 8;
        self->can_carry = 1;
    } else if (is_named(self, av1_g_00422398) || is_named(self, av1_g_004223a0)) {
        self->mode = 0;
    } else if (is_named(self, av1_g_004224c8)) {
        self->mode = 13;
    } else if (is_named(self, av1_g_00422620)) {
        self->mode = 1;
    } else if (is_named(self, av1_g_00423348)) {
        self->mode = 1;
        self->one_shot = 1;
    } else if (name_starts(self, av1_g_004225d0, 13)) {
        self->mode = 8;
        watch(self, 1);
        self->one_shot = 0;
    } else if (name_starts(self, av1_g_00423358, 11)) {
        self->mode = 8;
        watch(self, 0x20);
        self->one_shot = 1;
    } else if (name_starts(self, av1_g_00421b80, 7)) {
        self->mode = 8;
        self->one_shot = 0;
    } else if (is_named(self, av1_g_00423368)) {
        self->mode = 9;
        watch(self, 0xb);
        self->one_shot = 0;
    } else if (is_named(self, av1_g_00423378)) {
        self->mode = 11;
        watch(self, 0x12);
        self->one_shot = 0;
    } else if (is_named(self, av1_g_00423388)) {
        self->mode = 9;
        watch(self, 0x16);
        watch(self, 0x17);
        watch(self, 0x18);
        self->one_shot = 0;
    }
    self->effect = 0;
    av1_fn_002dcd88(PS2_ADDR(self), av1_g_00422f30, self->handle);
    return 1;
}
