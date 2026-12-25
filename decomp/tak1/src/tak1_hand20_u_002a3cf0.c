#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002ab6c0(void *particle, s32 drawing, s32 *count, s32 page); /* adds it to the packet */
extern void av1_fn_002ab980(u32 total, s32 texture, f32 bias); /* sends the packet */
extern void av1_fn_002a41e8(s32 list, s32 view); /* marks the ones that the view does not show as drawn */
extern void av1_fn_002a29c8(s32 list);
extern void av1_fn_002a2a00(s32 list);
extern void av1_fn_002ab520(s32 list);
extern void av1_fn_002abba8(s32 list);
extern void av1_fn_003949b0(void); /* sends the queued registers */
extern u8 av1_g_00440d10[];
extern u8 av1_g_003e58b0[];
extern u8 av1_g_004371b0[];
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
    u8 pad_00[0x18];
    s16 bias;               /* 0x18 */
    u8 pad_1a[0x3a];
    s32 drawing;            /* 0x54 */
} Kind;

typedef struct {
    s32 pad_00;
    s32 flags;              /* 0x04 */
    s32 pad_08;
    s32 kind;               /* 0x0c */
    u8 pad_10[0x94];
    u16 texture;            /* 0xa4 */
    u8 pad_a6[0x1a];
    s32 next;               /* 0xc0 */
} Particle;

typedef struct { s32 first; s32 pad_04[3]; } List;

typedef struct {
    u8 pad_000[0x20];
    List lists[3];          /* 0x020: one list per layer */
    u8 pad_050[0x1bc];
    s32 drawn;              /* 0x20c */
} ParticlePools;

#define POOLS ((ParticlePools *)(void *)av1_g_00440d10)
#define KIND(p) ((const Kind *)PS2_PTR((p)->kind))
#define NEXT(p) ((Particle *)PS2_PTR((p)->next))
/* All settings of the drawing hardware, by number. */
typedef struct { Setting all[24]; } Settings;
#define SETTINGS (((Settings *)(void *)av1_g_004371b0)->all)
#define REGISTERS ((Registers *)(void *)av1_g_003e58b0)

enum { BLEND = 3, DEPTH_WRITE = 6, ALPHA_REFERENCE = 19, BLEND_AMOUNT = 20 };
enum { DRAWN = 0x400 };
enum { DRAW_DEPTH = 0x400, DRAW_LIT = 0x800, DRAW_CUT_OUT = 0x8000, DRAW_ADDED = 0x10000 };
#define DRAW_STATE (DRAW_DEPTH | DRAW_LIT | DRAW_CUT_OUT | DRAW_ADDED)
enum { MOST_IN_PACKET = 104 };
enum { REG_ALPHA = 0x42, REG_TEST = 0x47, REG_ZBUF = 0x4e };
enum { QUEUE_SIZE = 32 };
#define FIXED(amount) ((u64)(amount) << 32)
#define DEPTH_OFF 0x100000000UL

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

static __inline__ void set_depth_write(s32 on) {
    Setting *setting = &SETTINGS[DEPTH_WRITE];
    if (!setting->locked && (setting->pending != 0 || setting->value.i != on)) {
        u64 depth;
        setting->value.i = on;
        setting->pending = 0;
        if (on) depth = REGISTERS->depth & ~DEPTH_OFF;
        else depth = REGISTERS->depth | DEPTH_OFF;
        REGISTERS->depth_write = (u16)on;
        REGISTERS->depth = depth;
        send(depth, REG_ZBUF);
    }
}

static __inline__ void set_alpha_reference(s32 reference) {
    Setting *setting = &SETTINGS[ALPHA_REFERENCE];
    if (!setting->locked && (setting->pending != 0 || setting->value.i != reference)) {
        u64 test = (REGISTERS->test & ~0xff0L) | ((u64)reference << 4);
        setting->value.i = reference;
        setting->pending = 0;
        REGISTERS->test = test;
        send(test, REG_TEST);
    }
}

/* Draws the particles of a list, in packets of particles that share a texture and a way of drawing. */
void func_002A3CF0(s32 list, s32 view, s32 *count) {
    Particle *next;

    if (POOLS->lists[list].first == 0) return;
    av1_fn_002a41e8(list, view);
    av1_fn_002a29c8(list);
    av1_fn_002ab520(list);
    next = (Particle *)PS2_PTR(POOLS->lists[list].first);
    while (next != 0) {
        Particle *particle = next;
        u32 total;
        s32 drawing, bias, texture;
        f32 amount;

        while (particle != 0 && (particle->flags & DRAWN)) particle = NEXT(particle);
        if (particle == 0) break;
        next = NEXT(particle);
        *count = 0;
        total = 0;
        texture = particle->texture;
        bias = KIND(particle)->bias;
        amount = (f32)bias * (5.0f * (1.0f / 32767.0f));
        drawing = KIND(particle)->drawing & DRAW_STATE;
        if (KIND(particle)->drawing & DRAW_DEPTH) set_depth_write(1);
        else set_depth_write(0);
        set_alpha_reference(drawing & DRAW_CUT_OUT ? 0x60 : 0);
        set_blend(drawing & DRAW_ADDED ? 8 : 1);
        while (particle != 0) {
            if (!(particle->flags & DRAWN) && particle->texture == texture && KIND(particle)->bias == bias
                && (KIND(particle)->drawing & DRAW_STATE) == drawing) {
                particle->flags |= DRAWN;
                POOLS->drawn++;
                total += av1_fn_002ab6c0(particle, drawing, count, (KIND(particle)->drawing >> 21) & 1);
            }
            particle = NEXT(particle);
            if (total > MOST_IN_PACKET) particle = 0;
        }
        av1_fn_002ab980(total, texture, amount);
    }
    av1_fn_002a2a00(list);
    av1_fn_002abba8(list);
}
