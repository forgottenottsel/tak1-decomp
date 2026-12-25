#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001386d0(void *self, u8 *path); /* the folder of the level */
extern const u8 *av1_fn_00139320(void *self); /* the name of the level */
extern s32 av1_fn_0028d6d8(s32 heap);
extern void av1_fn_0028d5c0(s32 line, const void *text, s32 heap, s32 a3); /* reports an error */
extern void av1_fn_0029e048(const ps2_u128 *strength, f32 randomness, f32 angle, f32 angle_step, f32 low, f32 high, f32 damping, f32 lifetime, s32 flags1, s32 flags2, s32 owner); /* makes a wind */
extern void av1_fn_0029e208(const ps2_u128 *position, f32 radius, f32 range, f32 speed, f32 acceleration, f32 amplitude, f32 damping, f32 lifetime, s32 flags1, s32 flags2, s32 owner); /* makes a ring of wind */
extern void av1_fn_002a0020(const ps2_u128 *position, const ps2_u128 *velocity, const ps2_u128 *strength, f32 radius, f32 delay, f32 lifetime, f32 a6, s32 a7); /* makes a gust */
extern s32 av1_fn_00330f20(const u8 *path); /* loads an XML file */
extern void av1_fn_00331328(s32 file); /* frees it */
extern s32 av1_fn_003313c0(s32 item, const u8 *name); /* finds an attribute */
extern f32 av1_fn_00331418(s32 item, const u8 *name); /* a number */
extern s32 av1_fn_00331460(s32 item, const u8 *name); /* a whole number */
extern void av1_fn_00331498(s32 item, const u8 *name, ps2_u128 *vector);
extern s32 av1_fn_00380ef8(u8 *text, const u8 *more); /* strcat */
extern s32 av1_fn_003811d0(s32 a, s32 b); /* strcmp */
extern const u8 av1_g_00420c40[];
extern const u8 av1_g_00422218[]; /* "X.xml" */
extern const u8 av1_g_00422220[]; /* "type" */
extern const u8 av1_g_00422228[]; /* "strength" */
extern const u8 av1_g_00422238[]; /* "randomness" */
extern const u8 av1_g_00422248[]; /* "sinanglestart" */
extern const u8 av1_g_00422258[]; /* "sinangleinc" */
extern const u8 av1_g_00422268[]; /* "sinmin" */
extern const u8 av1_g_00422270[]; /* "sinmax" */
extern const u8 av1_g_00422278[]; /* "damping" */
extern const u8 av1_g_00422280[]; /* "lifetime" */
extern const u8 av1_g_00422290[]; /* "flags1" */
extern const u8 av1_g_00422298[]; /* "flags2" */
extern const u8 av1_g_004222a0[]; /* "position" */
extern const u8 av1_g_004222b0[]; /* "startradius" */
extern const u8 av1_g_004222c0[]; /* "range" */
extern const u8 av1_g_004222c8[]; /* "radiusvelocity" */
extern const u8 av1_g_003f1f10[]; /* "radiusacceleration" */
extern const u8 av1_g_004222d8[]; /* "amplitude" */
extern const u8 av1_g_004222e8[]; /* "velocity" */
extern const u8 av1_g_004222f8[]; /* "radius" */
extern const u8 av1_g_00422300[]; /* "delay" */
extern s32 av1_g_003e5b38[9]; /* the names of the kinds of force, "POINT_FORCE" first */
extern u8 av1_g_00444350[];

typedef struct {
    u8 pad_0000[0x10];
    s32 heap;
} Memory;

typedef struct {
    u8 pad_0000[0xc];
    s32 first;
} XmlFile;

typedef struct {
    u8 pad_0000[0x18];
    s32 next;
} XmlItem;

typedef struct {
    u8 pad_0000[0x4];
    s32 text;
} XmlAttribute;

/* Makes the forces (winds, rings and gusts) that the XML file of the level lists. */
void func_0013AB30(void *self) {
    u8 path[256];
    const Memory *memory = (const Memory *)(const void *)av1_g_00444350;
    s32 owner = av1_fn_0028d6d8(memory->heap);
    s32 file;
    (void)av1_fn_001386d0(self, path);
    (void)av1_fn_00380ef8(path, av1_fn_00139320(self));
    (void)av1_fn_00380ef8(path, av1_g_00422218);
    file = av1_fn_00330f20(path);
    if (file) {
        s32 item;
        for (item = ((const XmlFile *)PS2_PTR(file))->first; item; item = ((const XmlItem *)PS2_PTR(item))->next) {
            ps2_u128 strength, position, velocity;
            const XmlAttribute *type = (const XmlAttribute *)PS2_PTR(av1_fn_003313c0(item, av1_g_00422220));
            u32 kind;
            for (kind = 0; kind < 9; kind++) {
                if (!av1_fn_003811d0(type->text, av1_g_003e5b38[kind])) break;
            }
            switch (kind) {
            case 1: {
                f32 randomness, angle, angle_step, low, high, damping, lifetime;
                s32 flags1, flags2;
                av1_fn_00331498(item, av1_g_00422228, &strength);
                randomness = av1_fn_00331418(item, av1_g_00422238);
                angle = av1_fn_00331418(item, av1_g_00422248);
                angle_step = av1_fn_00331418(item, av1_g_00422258);
                low = av1_fn_00331418(item, av1_g_00422268);
                high = av1_fn_00331418(item, av1_g_00422270);
                damping = av1_fn_00331418(item, av1_g_00422278);
                lifetime = av1_fn_00331418(item, av1_g_00422280);
                flags1 = (u16)av1_fn_00331460(item, av1_g_00422290);
                flags2 = (u8)av1_fn_00331460(item, av1_g_00422298);
                av1_fn_0029e048(&strength, randomness, angle, angle_step, low, high, damping, lifetime, flags1, flags2, owner);
                break;
            }
            case 2: {
                f32 radius, range, speed, acceleration, amplitude, damping, lifetime;
                s32 flags1, flags2;
                av1_fn_00331498(item, av1_g_004222a0, &position);
                radius = av1_fn_00331418(item, av1_g_004222b0);
                range = av1_fn_00331418(item, av1_g_004222c0);
                speed = av1_fn_00331418(item, av1_g_004222c8);
                acceleration = av1_fn_00331418(item, av1_g_003f1f10);
                amplitude = av1_fn_00331418(item, av1_g_004222d8);
                damping = av1_fn_00331418(item, av1_g_00422278);
                lifetime = av1_fn_00331418(item, av1_g_00422280);
                flags1 = (u16)av1_fn_00331460(item, av1_g_00422290);
                flags2 = (u8)av1_fn_00331460(item, av1_g_00422298);
                av1_fn_0029e208(&position, radius, range, speed, acceleration, amplitude, damping, lifetime, flags1, flags2, owner);
                break;
            }
            case 3: {
                f32 radius, delay, lifetime;
                av1_fn_00331498(item, av1_g_004222a0, &position);
                av1_fn_00331498(item, av1_g_004222e8, &velocity);
                av1_fn_00331498(item, av1_g_00422228, &strength);
                radius = av1_fn_00331418(item, av1_g_004222f8);
                delay = av1_fn_00331418(item, av1_g_00422300);
                lifetime = av1_fn_00331418(item, av1_g_00422280);
                av1_fn_002a0020(&position, &velocity, &strength, radius, delay, lifetime, 0.0f, 0);
                break;
            }
            case 0:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
                break;
            }
        }
        av1_fn_00331328(file);
    } else {
        av1_fn_0028d5c0(0x91, av1_g_00420c40, memory->heap, 0);
    }
}
