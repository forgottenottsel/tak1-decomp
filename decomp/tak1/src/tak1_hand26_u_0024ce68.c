#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00394cb8(u32 v);
extern void av1_fn_00394bf8(void);
extern void av1_fn_002574a8(f32 fovy, f32 aspect, f32 near_z, f32 far_z);
extern void av1_fn_0024d890(void);
/* sends the queued registers */
extern void av1_fn_003949b0(void);
extern u8 av1_g_003e58b0[];
extern u8 av1_g_004371b0[];
extern u8 av1_g_004410f8[];
extern s32 av1_g_00428ad0;
extern s32 av1_g_00428ad4;
extern s32 av1_g_00440f64[];

/* One render state. */
typedef struct {
    s32 is_dirty;       /* set it even when the value is the same */
    union {
        s32 number;
        f32 real;
    } value;
    u8 is_locked;
    u8 pad0009[3];
} State;

/* The render states that are used here. */
enum {
    STATE_2 = 2, STATE_BLEND = 3, STATE_DEPTH_WRITE = 6, STATE_9 = 9, STATE_15 = 15, STATE_PROJECTION = 16, STATE_ALPHA_TEST = 17,
    STATE_ALPHA_FUNCTION = 18, STATE_ALPHA_REFERENCE = 19, STATE_BLEND_AMOUNT = 20, STATE_22 = 22, STATE_23 = 23, STATE_26 = 26, STATE_DEPTH_TEST = 29
};
#define STATES ((State *)(void *)av1_g_004371b0)

/* Copies of the registers of the graphics chip. */
typedef struct {
    u64 test;           /* 0x00 */
    u64 unk0008;
    u64 zbuf;           /* 0x10 */
    u64 alpha;          /* 0x18 */
    u8 unk0020[0x44];
    u16 depth_function; /* 0x64 */
    s16 writes_depth;   /* 0x66 */
} Registers;
#define REGISTERS ((Registers *)(void *)av1_g_003e58b0)

typedef struct {
    u8 unk0000[0x17];
    u8 has_alpha_reference; /* 0x17 */
    u8 alpha_reference;     /* 0x18 */
} Settings;
#define SETTINGS ((const Settings *)(const void *)av1_g_004410f8)

typedef struct {
    f32 near_z;
    f32 far_z;
    f32 fovy;
    f32 aspect;
} Lens;

typedef struct {
    u8 unk0000[0x10];
    Lens lens;          /* 0x10 */
} Camera;

/* A register of the graphics chip and what goes into it. */
typedef struct {
    u64 value;
    u64 which;
} Setting;

enum { GS_ALPHA = 0x42, GS_TEST = 0x47, GS_ZBUF = 0x4e, QUEUE_SIZE = 32 };

static __inline__ void queue(u64 value, u64 which) {
    s32 count;
    Setting *setting;

    if (av1_g_00428ad0 == QUEUE_SIZE) av1_fn_003949b0();
    count = av1_g_00428ad0;
    setting = (Setting *)PS2_PTR(count * 16 + av1_g_00428ad4);
    count++;
    setting->which = which;
    setting->value = value;
    av1_g_00428ad0 = count;
}

static __inline__ void set_state(State *state, s32 value) {
    if (!state->is_locked) state->value.number = value;
}

static __inline__ s32 bits_of(f32 real) {
    union {
        f32 real;
        s32 number;
    } bits;
    bits.real = real;
    return bits.number;
}

static __inline__ void set_test(u64 test) {
    REGISTERS->test = test;
    queue(test, GS_TEST);
}

static __inline__ void set_depth_function(u16 function) {
    u64 bits;

    REGISTERS->depth_function = function;
    switch (function) {
    case 0: bits = 0; break;
    case 1: bits = 0x20000; break;
    case 7: bits = 0x40000; break;
    case 6: bits = 0x60000; break;
    case 2: case 3: case 4: case 5: default: return;
    }
    set_test((REGISTERS->test & ~0x60000UL) | bits);
}

static __inline__ void set_alpha_function(s32 function) {
    State *state = &STATES[STATE_ALPHA_FUNCTION];

    if (!state->is_locked && (state->is_dirty || state->value.number != function)) {
        state->value.number = function;
        state->is_dirty = 0;
        set_test((REGISTERS->test & ~0xeUL) | 0xc);
    }
}

static __inline__ void set_alpha_reference(s32 reference) {
    State *state = &STATES[STATE_ALPHA_REFERENCE];

    if (!state->is_locked && (state->is_dirty || state->value.number != reference)) {
        state->value.number = reference;
        state->is_dirty = 0;
        set_test((REGISTERS->test & ~0xff0UL) | (u64)reference << 4);
    }
}

static __inline__ void set_alpha_test(s32 is_on) {
    State *state = &STATES[STATE_ALPHA_TEST];

    if (!state->is_locked && (state->is_dirty || state->value.number != is_on)) {
        state->value.number = is_on;
        state->is_dirty = 0;
        set_test(is_on ? REGISTERS->test | 1 : REGISTERS->test & ~1UL);
    }
}

static __inline__ void set_state_23(s32 value) {
    State *state = &STATES[STATE_23];

    if (!state->is_locked && (state->is_dirty || state->value.number != value)) {
        state->value.number = value;
        state->is_dirty = 0;
    }
}

static __inline__ void set_depth_write(s32 is_on) {
    State *state = &STATES[STATE_DEPTH_WRITE];
    u64 zbuf;

    if (!state->is_locked && (state->is_dirty || state->value.number != is_on)) {
        state->value.number = is_on;
        state->is_dirty = 0;
        zbuf = REGISTERS->zbuf & ~0x100000000UL;
        REGISTERS->writes_depth = is_on;
        REGISTERS->zbuf = zbuf;
        queue(zbuf, GS_ZBUF);
    }
}

static __inline__ void set_alpha(u64 alpha) {
    REGISTERS->alpha = alpha;
    queue(alpha, GS_ALPHA);
}

static __inline__ void use_lens(const Lens *lens) {
    f32 far_z = lens->far_z;

    av1_fn_00394cb8(0);
    av1_fn_00394bf8();
    av1_fn_002574a8(lens->fovy, lens->aspect, lens->near_z, far_z);
}

static __inline__ void set_projection(s32 is_on, const Camera *camera) {
    State *state = &STATES[STATE_PROJECTION];

    if (!state->is_locked && (state->is_dirty || state->value.number != is_on)) {
        state->value.number = is_on;
        state->is_dirty = 0;
        use_lens(&camera->lens);
    }
}

/* Uses the blend amount, if the kind of blending has one. */
static __inline__ void use_blend_amount(const State *states) {
    if (states[STATE_BLEND].value.number == 7) {
        set_alpha((u64)(s32)(states[STATE_BLEND_AMOUNT].value.real * 128.0f) << 32 | 0x64);
    }
}

static __inline__ void set_blend_amount(s32 amount) {
    if (!STATES[STATE_BLEND_AMOUNT].is_locked) {
        STATES[STATE_BLEND_AMOUNT].value.number = amount;
        use_blend_amount(STATES);
    }
}

/* Sets the render states that a new picture starts with. */
void func_0024CE68(void) {
    const Camera *camera;

    set_state(&STATES[STATE_22], -1);
    set_state(&STATES[STATE_2], 1);
    if (!STATES[STATE_BLEND].is_locked) {
        STATES[STATE_BLEND].value.number = 1;
        set_alpha(0x8000000044UL);
    }
    set_state(&STATES[STATE_9], 1);
    set_state(&STATES[STATE_15], 0);
    camera = (const Camera *)PS2_PTR(av1_g_00440f64[0]);
    if (camera != 0) set_projection(1, camera);
    set_state(&STATES[STATE_26], bits_of(1.0f));
    set_state_23(0);
    set_depth_write(1);
    set_depth_function(7);
    set_state(&STATES[STATE_DEPTH_TEST], 1);
    set_depth_function(REGISTERS->depth_function);
    if (SETTINGS->has_alpha_reference) {
        set_alpha_function(6);
        set_alpha_reference(SETTINGS->alpha_reference);
    } else {
        set_alpha_function(6);
        set_alpha_reference(0);
    }
    set_alpha_test(1);
    set_blend_amount(bits_of(1.0f));
    av1_fn_0024d890();
}
