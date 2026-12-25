#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002a0980(void);
extern void av1_fn_00394cb8(s32 mode);
extern void av1_fn_00257c30(void);
extern void av1_fn_00257cf8(void);
extern void av1_fn_00257b40(void);
extern void av1_fn_0024d9c8(void);
extern void av1_fn_002b0c78(s32 shadow); /* draws one */
extern void av1_fn_003949b0(void); /* sends the queued registers */
extern u8 av1_g_003e58b0[];
extern u8 av1_g_004371b0[];
extern u8 av1_g_00441148[];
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
    u8 pad_00[0x10];
    s32 first;              /* 0x10: address of the first shadow; each starts with the address of the next */
    u8 pad_14[0x10];
    u8 enabled;             /* 0x24 */
    u8 pad_25[2];
    u8 drawn;               /* 0x27 */
} Shadows;

/* All settings of the drawing hardware, by number. */
typedef struct { Setting all[24]; } Settings;
#define SETTINGS (((Settings *)(void *)av1_g_004371b0)->all)
#define REGISTERS ((Registers *)(void *)av1_g_003e58b0)
#define SHADOWS ((Shadows *)(void *)av1_g_00441148)

enum { BLEND = 3, DEPTH_TEST = 5, DEPTH_WRITE = 6, COLOUR = 22, LIGHTING = 23 };
enum { REG_TEST = 0x47, REG_ZBUF = 0x4e };
enum { QUEUE_SIZE = 32 };
#define DEPTH_TEST_BITS 0x60000UL

static __inline__ void send(u64 value, u64 reg) {
    s32 count;
    u64 *p;
    if (av1_g_00428ad0 == QUEUE_SIZE) av1_fn_003949b0();
    count = av1_g_00428ad0;
    p = (u64 *)PS2_PTR(count * 16 + av1_g_00428ad4);
    p[1] = reg;
    p[0] = value;
    av1_g_00428ad0 = count + 1;
}

static __inline__ void set_lighting(s32 on) {
    Setting *setting = &SETTINGS[LIGHTING];
    if (!setting->locked && (setting->pending != 0 || setting->value.i != on)) {
        setting->value.i = on;
        setting->pending = 0;
    }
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

/* Draws the shadows, without lighting or depth writes and with a depth test that always passes. */
void func_002B0A40(void) {
    Shadows *shadows = SHADOWS;
    s32 shadow;
    u16 depth_test;

    if (!shadows->enabled || !av1_fn_002a0980()) return;
    shadows->drawn = 0;
    if (!shadows->first) return;
    av1_fn_00394cb8(0);
    av1_fn_00257c30();

    depth_test = REGISTERS->depth_test;
    set_depth_test(1);
    REGISTERS->depth_test = depth_test;
    SETTINGS[DEPTH_TEST].locked = 1;
    set_depth_write(0);
    SETTINGS[DEPTH_WRITE].locked = 1;
    set_lighting(0);
    SETTINGS[LIGHTING].locked = 1;

    for (shadow = SHADOWS->first; shadow; shadow = *(s32 *)PS2_PTR(shadow)) av1_fn_002b0c78(shadow);

    av1_fn_00394cb8(0);
    av1_fn_00257cf8();
    av1_fn_00257b40();
    SETTINGS[DEPTH_TEST].locked = 0;
    SETTINGS[DEPTH_WRITE].locked = 0;
    SETTINGS[LIGHTING].locked = 0;
    SETTINGS[COLOUR].locked = 0;
    SETTINGS[BLEND].locked = 0;
    av1_fn_0024d9c8();
}
