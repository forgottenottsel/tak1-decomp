#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0024d890(void); /* turns all texture stages off */
extern void av1_fn_003949b0(void); /* sends the queued registers */
extern u8 av1_g_003e58b0[];
extern u8 av1_g_004371b0[];
extern u8 av1_g_004410f8[];
extern s32 av1_g_00428ad0; /* registers in the queue */
extern s32 av1_g_00428ad4; /* the queue */

/* A drawing setting that can be locked against changes. */
typedef struct {
    s32 pending;
    union { s32 i; f32 f; } value; /* 0x04 */
    u8 locked;              /* 0x08 */
} Setting;

/* The drawing registers as they were last sent. */
typedef struct {
    u64 test;               /* 0x00 */
    u64 pad_08;
    u64 depth;              /* 0x10 */
    u64 alpha;              /* 0x18 */
    u8 pad_20[0x44];
    u16 depth_test;         /* 0x64 */
    u16 depth_write;        /* 0x66 */
} Registers;

typedef struct {
    u8 pad_00[0x1c];
    u8 shown;               /* 0x1c */
} Overlay;

/* All settings of the drawing hardware, by number. */
typedef struct { Setting all[24]; } Settings;
#define SETTINGS (((Settings *)(void *)av1_g_004371b0)->all)
#define REGISTERS ((Registers *)(void *)av1_g_003e58b0)
#define OVERLAY ((const Overlay *)(const void *)av1_g_004410f8)

enum { BLEND = 3, BLEND_ON = 4, DEPTH_TEST = 5, DEPTH_WRITE = 6, BLEND_AMOUNT = 20, COLOUR = 22, LIGHTING = 23 };
enum { REG_ALPHA = 0x42, REG_TEST = 0x47, REG_ZBUF = 0x4e };
enum { QUEUE_SIZE = 32 };
#define FIXED(amount) ((u64)(amount) << 32)
#define DEPTH_TEST_BITS 0x60000UL


static __inline__ void send(u64 value, u64 reg) {
    s32 count;
    u64 *p;
    if (av1_g_00428ad0 == QUEUE_SIZE) av1_fn_003949b0();
    count = av1_g_00428ad0;
    p = (u64 *)PS2_PTR(count * 16 + av1_g_00428ad4);
    count++;
    p[0] = value;
    p[1] = reg;
    av1_g_00428ad0 = count;
}

static __inline__ void set_blend(s32 blend) {
    Setting *setting = &SETTINGS[BLEND];
    if (!setting->locked) {
        u64 alpha;
        setting->value.i = blend;
        switch (blend) {
        default:
            PS2_EE_BREAK1();
        case 1: alpha = FIXED(0x80) | 0x44; break;
        case 6: alpha = 0x20; break;
        case 4: alpha = FIXED(0x80) | 0x68; break;
        case 2: alpha = FIXED(0x80) | 0x89; break;
        case 7: alpha = FIXED((s32)(SETTINGS[BLEND_AMOUNT].value.f * 128.0f)) | 0x64; break;
        case 10: alpha = FIXED(0x80) | 0xa4; break;
        case 8: alpha = FIXED(0x80) | 0x48; break;
        case 9: alpha = FIXED(0x80) | 0xa1; break;
        }
        REGISTERS->alpha = alpha;
        send(alpha, REG_ALPHA);
    }
}

static __inline__ void set_lighting(s32 on) {
    Setting *setting = &SETTINGS[LIGHTING];
    if (!setting->locked && (setting->pending != 0 || setting->value.i != on)) {
        setting->value.i = on;
        setting->pending = 0;
    }
}

static __inline__ void set_colour(s32 colour) {
    Setting *setting = &SETTINGS[COLOUR];
    if (!setting->locked) setting->value.i = colour;
}

static __inline__ void set_depth_test(u32 test) {
    u64 bits, value;
    REGISTERS->depth_test = (u16)test;
    switch (test) {
    case 0: bits = 0; break;
    case 1: bits = 0x20000; break;
    case 7: bits = 0x40000; break;
    case 6: bits = 0x60000; break;
    case 2:
    case 3:
    case 4:
    case 5:
    default: return;
    }
    value = (REGISTERS->test & ~DEPTH_TEST_BITS) | bits;
    REGISTERS->test = value;
    send(value, REG_TEST);
}

static __inline__ void set_depth_write(s32 on) {
    Setting *setting = &SETTINGS[DEPTH_WRITE];
    if (!setting->locked && (setting->pending != 0 || setting->value.i != on)) {
        u64 depth;
        setting->value.i = on;
        setting->pending = 0;
        depth = REGISTERS->depth | 0x100000000UL;
        REGISTERS->depth_write = (u16)on;
        REGISTERS->depth = depth;
        send(depth, REG_ZBUF);
    }
}

/* Prepares for drawing effects with a way of blending: no lighting, no depth writes; the settings stay locked. */
void func_002AC9E8(s32 blend) {
    set_blend(blend);
    set_lighting(0);
    set_colour(-1);
    if (OVERLAY->shown) set_colour((s32)0xff8080ffU);
    set_depth_test(REGISTERS->depth_test);
    set_depth_write(0);
    set_depth_test(7);
    SETTINGS[BLEND].locked = 1;
    SETTINGS[LIGHTING].locked = 1;
    SETTINGS[COLOUR].locked = 1;
    SETTINGS[DEPTH_TEST].locked = 1;
    SETTINGS[DEPTH_WRITE].locked = 1;
    SETTINGS[BLEND_ON].locked = 1;
    av1_fn_0024d890();
}
