/* Drawing: hands a material's settings to the drawing hardware. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u32 av1_g_0042cc18; /* how many textures are drawn at once */
extern s32 av1_g_00428ad0; /* registers in the queue */
extern s32 av1_g_00428ad4; /* the queue */
extern u8 av1_g_003e58b0[];
extern u8 av1_g_004371b0[];
/* Sets up one texture stage. */
extern void av1_fn_0024d6c0(s32 stage, s32 on, s32 texture, s32 mode, s32 wrap_u, s32 wrap_v, s32 filter);
extern u16 av1_fn_00254818(void); /* the texture to show instead */
extern u16 av1_fn_00254828(void); /* the texture that is replaced */
extern u16 av1_fn_003949a0(void); /* is a texture replaced? */
extern void av1_fn_003949b0(void); /* sends the queued registers */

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
} Registers;

typedef struct {
    s16 texture;            /* 0x00 */
    u8 mode;                /* 0x02 */
    u8 blend;               /* 0x03 */
    u8 wrap_u;              /* 0x04 */
    u8 wrap_v;              /* 0x05 */
    u8 filter;              /* 0x06 */
    u8 flags;               /* 0x07 */
    u8 pad_08[0x20];
} Layer;
typedef struct { Layer layers[2]; } Material;

/* All settings of the drawing hardware, by number. */
typedef struct { Setting all[24]; } Settings;
#define SETTINGS (((Settings *)(void *)av1_g_004371b0)->all)
#define REGISTERS ((Registers *)(void *)av1_g_003e58b0)

enum { BLEND = 3, ALPHA_TEST = 17, ALPHA_REFERENCE = 19, BLEND_AMOUNT = 20 };
enum { NO_TEXTURE = 0, ONE_TEXTURE = 1, TWO_TEXTURES = 2 };
enum { CUT_OUT = 0x40, CUT_OUT_ALPHA = 0x60 };
enum { MODE_NO_ALPHA_TEST = 6 };
enum { REG_ALPHA = 0x42, REG_TEST = 0x47 };
enum { QUEUE_SIZE = 32 };
#define FIXED(amount) ((u64)(amount) << 32)
#define ALPHA_REFERENCE_BITS 0xff0UL
#define ALPHA_TEST_BIT 1UL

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

static __inline__ void set_alpha_reference(s32 reference) {
    Setting *setting = &SETTINGS[ALPHA_REFERENCE];
    if (!setting->locked && (setting->pending != 0 || setting->value.i != reference)) {
        u64 test = (REGISTERS->test & ~ALPHA_REFERENCE_BITS) | ((u64)reference << 4);
        setting->value.i = reference;
        setting->pending = 0;
        REGISTERS->test = test;
        send(test, REG_TEST);
    }
}

static __inline__ void set_alpha_test(s32 on) {
    Setting *setting = &SETTINGS[ALPHA_TEST];
    if (!setting->locked && (setting->pending != 0 || setting->value.i != on)) {
        u64 test = (REGISTERS->test & ~ALPHA_TEST_BIT) | (u64)on;
        setting->value.i = on;
        setting->pending = 0;
        REGISTERS->test = test;
        send(test, REG_TEST);
    }
}

static __inline__ void stage_off(s32 stage) { av1_fn_0024d6c0(stage, 0, 0, 0, 0, 0, 0); }

/* Shows a texture on the first stage, with the material's own settings. */
static __inline__ void show_texture(const Material *material, s32 texture) {
    av1_fn_0024d6c0(0, 1, texture, material->layers[0].mode, material->layers[0].wrap_u, material->layers[0].wrap_v, material->layers[0].filter);
}

/* Sets textures, blending and alpha test for a material. */
void func_002509E8(void *a0) {
    const Material *material = (const Material *)a0;

    switch (av1_g_0042cc18) {
    case NO_TEXTURE:
        stage_off(0);
        stage_off(1);
        set_blend(1);
        set_alpha_reference(0);
        break;
    case ONE_TEXTURE:
        if (av1_fn_003949a0()) {
            av1_fn_00254818(); /* result not used */
            if (material->layers[0].texture == av1_fn_00254828())
                show_texture(material, av1_fn_00254818());
            else
                show_texture(material, material->layers[0].texture);
        } else {
            show_texture(material, material->layers[0].texture);
        }
        stage_off(1);
        set_blend(material->layers[0].blend);
        set_alpha_reference(material->layers[0].flags & CUT_OUT ? CUT_OUT_ALPHA : 0);
        break;
    case TWO_TEXTURES:
        show_texture(material, material->layers[0].texture);
        av1_fn_0024d6c0(1, 1, material->layers[1].texture, material->layers[1].mode, material->layers[1].wrap_u, material->layers[1].wrap_v, material->layers[0].filter);
        set_blend(material->layers[0].blend);
        set_alpha_reference(material->layers[0].flags & CUT_OUT ? CUT_OUT_ALPHA : 0);
        break;
    }
    if (material->layers[0].mode == MODE_NO_ALPHA_TEST) set_alpha_test(0);
}
