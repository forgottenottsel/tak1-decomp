#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad00[8];
    f32 damage;          /* 0x08 */
    f32 radius;          /* 0x0c */
    u8 pad10[0x18];
    s32 effect;          /* 0x28 */
    u8 pad2c[0xc];
    s32 sound;           /* 0x38 */
} Blast;

typedef struct {
    ps2_u128 position;
    f32 inner_radius;    /* 0x10: full damage */
    f32 outer_radius;    /* 0x14 */
    f32 damage;          /* 0x18 */
    u8 kind;             /* 0x1c */
} BlastMessage;

extern s32 av1_gp_00421f38;
extern s32 av1_g_0042820c;
extern u8 av1_g_004442a8[];
extern const char av1_g_00422e60[]; /* "napefire" */
extern const char av1_g_00424b00[]; /* "napejar_explode" */
extern s32 av1_fn_00151cc8(s32 table, s32 id);
extern void av1_fn_002273c0(s32 camera, f32 strength, f32 time, f32 frequency, f32 inner, f32 outer, ps2_u128 position);
extern void av1_fn_00288230(s32 sound, ps2_u128 position, s32 flags);
extern s32 av1_fn_002a2f48(const char *effect, const void *position, s32 a2, s32 a3, s32 t0, f32 delay, f32 scale, s32 t1, f32 f14,
                           f32 f15, s32 t2, s32 t3, s32 stack);
extern void av1_fn_002c3920(void *sender, s32 id, s32 target, s32 from, s32 value);
extern void av1_fn_002c3a80(void *sender, s32 id, s32 target, s32 from, s32 value);
extern void av1_fn_002c3b48(void *sender, s32 id, void *message, s32 from);
extern void av1_fn_002dc8b8(s32 self, f32 delay);

#define S32AT(p, off) (*(s32 *)PS2_PTR((p) + (off)))
#define POSITION(p) (*(ps2_u128 *)PS2_PTR((p) + 0x40))
#define VTHIS(p, vt, off) ((p) + *(s16 *)PS2_PTR(S32AT(p, vt) + (off)))
#define VFN(p, vt, off) S32AT(S32AT(p, vt), (off) + 4)

/* A carried jar goes off: shakes the camera, plays its effects and hurts what is near, then the object is taken away. */
void func_0018FCC0(s32 self, s32 quiet) {
    if (S32AT(self, 0x65c) != 0 && S32AT(S32AT(self, 0x65c), 0x4c) != -1) {
        s32 item = av1_fn_00151cc8(av1_gp_00421f38 + 0x20, S32AT(S32AT(self, 0x65c), 0x4c));
        if (item != 0) {
            s32 kind = PS2_CALLFN(s32, (s32), VFN(item, 0x60, 0x10))(VTHIS(item, 0x60, 0x10));
            if (kind == 1) {
                const Blast *blast = (const Blast *)PS2_PTR(item + 0xb8);
                BlastMessage message;
                if (quiet == 0) av1_fn_002273c0(av1_g_0042820c, 0.5f, 0.4f, 20.0f, 5.0f, 15.0f, POSITION(self));
                av1_fn_00288230(blast->sound, POSITION(self), 0);
                av1_fn_002a2f48((const char *)PS2_PTR(blast->effect), &POSITION(self), 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0);
                av1_fn_002a2f48(av1_g_00422e60, &POSITION(self), 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0);
                av1_fn_002a2f48(av1_g_00424b00, &POSITION(self), 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0);
                message.position = POSITION(self);
                message.inner_radius = blast->radius * 0.5f;
                message.outer_radius = blast->radius;
                message.damage = blast->damage;
                message.kind = 1;
                if (quiet == 0) {
                    av1_fn_002c3b48(av1_g_004442a8, 0x30016, &message, self);
                    av1_fn_002273c0(av1_g_0042820c, 0.5f, 0.25f, 20.0f, 5.0f, 15.0f, POSITION(self));
                }
            }
        }
    }
    S32AT(self, 0x68c) = 0;
    *(u8 *)PS2_PTR(self + 0x689) = 0;
    av1_fn_002c3920(av1_g_004442a8, 0x10024, 0, self, 0);
    if (S32AT(self, 0x650) != 0) av1_fn_002c3a80(av1_g_004442a8, 0x20006, self, self, S32AT(self, 0x650));
    PS2_CALLFN(void, (s32, s32), VFN(self, 0x30, 0x60))(VTHIS(self, 0x30, 0x60), 1);
    av1_fn_002dc8b8(self, 2.0f);
}
