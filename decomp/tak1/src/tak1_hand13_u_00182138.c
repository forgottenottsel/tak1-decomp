#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001579b0(s32 self, const void *info);
extern s32 av1_fn_001820b8(void);
extern s32 av1_g_0042c990;
extern u8 av1_g_003fff00[];
extern u8 av1_g_003ffee0[];
extern u8 av1_g_003ffe18[];
extern u8 av1_g_003fffa8[];
extern u8 av1_g_00420b48[];

#define S32AT(p, off) (*(s32 *)PS2_PTR((p) + (off)))
#define U32AT(p, off) (*(u32 *)PS2_PTR((p) + (off)))
#define F32AT(p, off) (*(f32 *)PS2_PTR((p) + (off)))
#define U8AT(p, off)  (*(u8 *)PS2_PTR((p) + (off)))

/* Constructor: base object, method tables, then every timer and handle set to "none". */
s32 func_00182138(s32 self) {
    av1_fn_001579b0(self, &av1_g_0042c990);
    S32AT(self, 0x1f0) = PS2_ADDR(av1_g_003fff00);
    S32AT(self, 0x218) = PS2_ADDR(av1_g_003ffee0);
    S32AT(self, 0x51c) = PS2_ADDR(av1_g_003ffe18);
    S32AT(self, 0x30) = PS2_ADDR(av1_g_003fffa8);
    U8AT(self, 0x809) = 0;
    U8AT(self, 0x80a) = 0;
    U8AT(self, 0x812) = 0;
    U8AT(self, 0x813) = 0;
    U8AT(self, 0x8f0) = 0;
    U8AT(self, 0x8f1) = 0;
    S32AT(self, 0x7c8) = -1;
    F32AT(self, 0x7b0) = -1.0f;
    F32AT(self, 0x7bc) = -1.0f;
    F32AT(self, 0x7b4) = -1.0f;
    F32AT(self, 0x824) = -1.0f;
    F32AT(self, 0x820) = -1.0f;
    F32AT(self, 0x7b8) = -1.0f;
    S32AT(self, 0x830) = PS2_ADDR(av1_g_00420b48);
    U32AT(self, 0x834) = 0xffffffffU;
    F32AT(self, 0x82c) = 8.0f;
    F32AT(self, 0x818) = -1.0f;
    S32AT(self, 0x838) = 2;
    S32AT(self, 0x90c) = -1;
    S32AT(self, 0x910) = av1_fn_001820b8();
    S32AT(self, 0x914) = 0;
    S32AT(self, 0x918) = 0;
    U8AT(self, 0x808) = 0;
    return self;
}
