#include "ps2_types.h"

extern s32 av1_s9w5s3_fn_00124418(u8 *a0, u8 *a1);
extern s32 av1_s9w5s3_fn_002c43c0(u8 *obj, u8 *s);
extern u8 av1_s9w5s3_g_003f0ed0[];
extern u8 av1_s9w5s3_g_003f1248[];
extern u8 av1_s9w5s3_g_003f1260[];
extern u8 av1_s9w5s3_g_003f1278[];
extern u8 av1_s9w5s3_g_003f1290[];
extern u8 av1_s9w5s3_g_003f12a8[];
extern u8 av1_s9w5s3_g_003f12c0[];
extern u8 av1_s9w5s3_g_003f12e0[];
extern u8 av1_s9w5s3_g_003f1308[];
extern u8 av1_s9w5s3_g_003f1328[];
extern u8 av1_s9w5s3_g_003f1348[];
extern u8 av1_s9w5s3_g_003f1368[];
extern u8 av1_s9w5s3_g_003f1388[];
extern u8 av1_s9w5s3_g_003f13a0[];
extern u8 av1_s9w5s3_g_003f13b8[];
extern u8 av1_s9w5s3_g_003f13d0[];
extern u8 av1_s9w5s3_g_003f13e8[];
extern u8 av1_s9w5s3_g_003f1400[];
extern u8 av1_s9w5s3_g_003f1418[];
extern u8 av1_s9w5s3_g_003f1430[];
extern u8 av1_s9w5s3_g_003f1448[];
extern u8 av1_s9w5s3_g_003f1460[];
extern u8 av1_s9w5s3_g_003f1478[];
extern u8 av1_s9w5s3_g_003f1490[];
extern u8 av1_s9w5s3_g_003f14a8[];
extern u8 av1_s9w5s3_g_003f14c0[];
extern u8 av1_s9w5s3_g_003f14e0[];
extern u8 av1_s9w5s3_g_003f14f8[];
extern u8 av1_s9w5s3_g_003f1510[];
extern u8 av1_s9w5s3_g_003f1528[];
extern u8 av1_s9w5s3_g_00420b48[];
extern u8 av1_s9w5s3_g_00420bd8[];
extern u8 av1_s9w5s3_g_00421af8[];
extern u8 av1_s9w5s3_g_00421b68[];
extern u8 av1_s9w5s3_g_00421b70[];
extern u8 av1_s9w5s3_g_00421b80[];
extern u8 av1_s9w5s3_g_00421b88[];
extern u8 av1_s9w5s3_g_00421b90[];
extern u8 av1_s9w5s3_g_00421ba0[];
extern u8 av1_s9w5s3_g_00421bb0[];
extern u8 av1_s9w5s3_g_00421bc0[];
extern u8 av1_s9w5s3_g_00421bd0[];
extern u8 av1_s9w5s3_g_00421be0[];
extern u8 av1_s9w5s3_g_00444350[];
extern void *av1_s9w5s3_fn_00122670(u8 *a0, u8 *a1);
extern void av1_s9w5s3_fn_001226b0(u8 *a0, u8 *a1, s32 a2, s32 a3);
extern void av1_s9w5s3_fn_001226e8(u8 *a0, u8 *a1);
extern void av1_s9w5s3_fn_00122738(void *a0, void *a1);
extern void av1_s9w5s3_fn_00122790(void *a0, void *a1);
extern void av1_s9w5s3_fn_0025aa48(void);
extern void av1_s9w5s3_fn_002874b0(u8 *a0, u8 *a1);
extern void av1_s9w5s3_fn_00287b38(u8 *a0, s32 a1);
extern void av1_s9w5s3_fn_0028b588(void);
extern void av1_s9w5s3_fn_0028d708(u8 *a0, void *a1, s32 a2);
extern void av1_s9w5s3_fn_0028d940(s32 a0, s32 a1);
extern void av1_s9w5s3_fn_002c4b80(u8 *a0, u8 *a1, s32 a2);

void av1_s9w5s3_00122308(u8 *arg0) {
    u8 sp[0x10];
    s32 temp_v0;
    void *temp_s2;

    temp_v0 = av1_s9w5s3_fn_00124418(arg0 + 0x51D8, av1_s9w5s3_g_00421b68);
    if (temp_v0 != 0) {
        av1_s9w5s3_fn_0028d940(temp_v0, 1);
    }
    av1_s9w5s3_fn_002c43c0(av1_s9w5s3_g_00444350, av1_s9w5s3_g_00420b48);
    av1_s9w5s3_fn_00287b38(av1_s9w5s3_g_00421b70, 4);
    av1_s9w5s3_fn_00122670(arg0, av1_s9w5s3_g_003f1248);
    temp_s2 = av1_s9w5s3_fn_00122670(arg0, av1_s9w5s3_g_003f1260);
    av1_s9w5s3_fn_001226e8(arg0, av1_s9w5s3_g_003f1278);
    av1_s9w5s3_fn_00122738(arg0, av1_s9w5s3_g_003f1290);
    av1_s9w5s3_fn_00122738(arg0, av1_s9w5s3_g_003f12a8);
    av1_s9w5s3_fn_0028d708(sp, temp_s2, 0);
    av1_s9w5s3_fn_002874b0(sp, av1_s9w5s3_g_003f1260);
    av1_s9w5s3_fn_00122670(arg0, av1_s9w5s3_g_003f12c0);
    av1_s9w5s3_fn_00122670(arg0, av1_s9w5s3_g_003f12e0);
    av1_s9w5s3_fn_002c4b80(av1_s9w5s3_g_00444350, av1_s9w5s3_g_00421b80, 1);
    av1_s9w5s3_fn_001226e8(arg0, av1_s9w5s3_g_003f1308);
    av1_s9w5s3_fn_00122738(arg0, av1_s9w5s3_g_003f1328);
    av1_s9w5s3_fn_00122738(arg0, av1_s9w5s3_g_003f1348);
    av1_s9w5s3_fn_00122790(arg0, av1_s9w5s3_g_003f1368);
    av1_s9w5s3_fn_002c4b80(av1_s9w5s3_g_00444350, av1_s9w5s3_g_00421b88, 1);
    av1_s9w5s3_fn_002c4b80(av1_s9w5s3_g_00444350, av1_s9w5s3_g_00421b90, 1);
    av1_s9w5s3_fn_001226e8(arg0, av1_s9w5s3_g_003f1388);
    av1_s9w5s3_fn_00122738(arg0, av1_s9w5s3_g_003f13a0);
    av1_s9w5s3_fn_00122790(arg0, av1_s9w5s3_g_003f13b8);
    av1_s9w5s3_fn_001226b0(arg0, av1_s9w5s3_g_00421af8, 0, 0);
    av1_s9w5s3_fn_002c4b80(av1_s9w5s3_g_00444350, av1_s9w5s3_g_00420bd8, 1);
    av1_s9w5s3_fn_002c4b80(av1_s9w5s3_g_00444350, av1_s9w5s3_g_00421ba0, 1);
    av1_s9w5s3_fn_002c4b80(av1_s9w5s3_g_00444350, av1_s9w5s3_g_00421bb0, 1);
    av1_s9w5s3_fn_002c4b80(av1_s9w5s3_g_00444350, av1_s9w5s3_g_00421bc0, 1);
    av1_s9w5s3_fn_002c4b80(av1_s9w5s3_g_00444350, av1_s9w5s3_g_00421bd0, 1);
    av1_s9w5s3_fn_002c4b80(av1_s9w5s3_g_00444350, av1_s9w5s3_g_00421be0, 1);
    av1_s9w5s3_fn_002c4b80(av1_s9w5s3_g_00444350, av1_s9w5s3_g_003f13d0, 1);
    av1_s9w5s3_fn_00122670(arg0, av1_s9w5s3_g_003f0ed0);
    av1_s9w5s3_fn_00122670(arg0, av1_s9w5s3_g_003f13e8);
    av1_s9w5s3_fn_00122670(arg0, av1_s9w5s3_g_003f1400);
    av1_s9w5s3_fn_00122670(arg0, av1_s9w5s3_g_003f1418);
    av1_s9w5s3_fn_00122670(arg0, av1_s9w5s3_g_003f1430);
    av1_s9w5s3_fn_00122670(arg0, av1_s9w5s3_g_003f1448);
    av1_s9w5s3_fn_00122670(arg0, av1_s9w5s3_g_003f1460);
    av1_s9w5s3_fn_00122670(arg0, av1_s9w5s3_g_003f1478);
    av1_s9w5s3_fn_00122670(arg0, av1_s9w5s3_g_003f1490);
    av1_s9w5s3_fn_00122670(arg0, av1_s9w5s3_g_003f14a8);
    av1_s9w5s3_fn_00122670(arg0, av1_s9w5s3_g_003f14c0);
    av1_s9w5s3_fn_00122670(arg0, av1_s9w5s3_g_003f14e0);
    av1_s9w5s3_fn_00122670(arg0, av1_s9w5s3_g_003f14f8);
    av1_s9w5s3_fn_00122670(arg0, av1_s9w5s3_g_003f1510);
    av1_s9w5s3_fn_00122670(arg0, av1_s9w5s3_g_003f1528);
    av1_s9w5s3_fn_0025aa48();
    av1_s9w5s3_fn_0028b588();
}
void av1_s9w5s3_0033f990(u8 *arg0) {
    {
        void *vt = *(void **)(arg0 + 0x1A0);
        void (*fn)(void *, f32, f32) = *(void (**)(void *, f32, f32))((u8 *)vt + 0xA4);
        fn(arg0 + *(s16 *)((u8 *)vt + 0xA0), 0.0f, 0.0f);
    }
    {
        void *vt = *(void **)(arg0 + 0x1A0);
        void (*fn)(void *, f32, f32) = *(void (**)(void *, f32, f32))((u8 *)vt + 0x84);
        fn(arg0 + *(s16 *)((u8 *)vt + 0x80),
           (f32)(*(s32 *)(arg0 + 0x1C)),
           (f32)(*(s32 *)(arg0 + 0x20)));
    }
    {
        void *vt = *(void **)(arg0 + 0x1A0);
        void (*fn)(void *, f32) = *(void (**)(void *, f32))((u8 *)vt + 0xD4);
        fn(arg0 + *(s16 *)((u8 *)vt + 0xD0), 0.0f);
    }
    {
        void *vt = *(void **)(arg0 + 0x1A0);
        void (*fn)(void *, f32, f32) = *(void (**)(void *, f32, f32))((u8 *)vt + 0xE4);
        fn(arg0 + *(s16 *)((u8 *)vt + 0xE0), 0.0f, 0.0f);
    }
    {
        void *vt = *(void **)(arg0 + 0x1A0);
        void (*fn)(void *, f32, f32) = *(void (**)(void *, f32, f32))((u8 *)vt + 0xEC);
        fn(arg0 + *(s16 *)((u8 *)vt + 0xE8), 0.0f, 0.0f);
    }
    {
        void *vt = *(void **)(arg0 + 0x1A0);
        void (*fn)(void *, f32, f32) = *(void (**)(void *, f32, f32))((u8 *)vt + 0xC4);
        fn(arg0 + *(s16 *)((u8 *)vt + 0xC0), 1.0f, 1.0f);
    }
    {
        void *vt = *(void **)(arg0 + 0x1A0);
        void (*fn)(void *, f32, f32, f32, f32) = *(void (**)(void *, f32, f32, f32, f32))((u8 *)vt + 0x104);
        fn(arg0 + *(s16 *)((u8 *)vt + 0x100), 1.0f, 1.0f, 1.0f, 1.0f);
    }
    {
        void *vt = *(void **)(arg0 + 0x1A0);
        void (*fn)(void *, f32, f32, f32, f32) = *(void (**)(void *, f32, f32, f32, f32))((u8 *)vt + 0x124);
        fn(arg0 + *(s16 *)((u8 *)vt + 0x120), 1.0f, 1.0f, 1.0f, 1.0f);
    }
    {
        void *vt = *(void **)(arg0 + 0x1A0);
        void (*fn)(void *, s32, f32, f32, f32, f32) = *(void (**)(void *, s32, f32, f32, f32, f32))((u8 *)vt + 0x144);
        fn(arg0 + *(s16 *)((u8 *)vt + 0x140), 0, 1.0f, 1.0f, 1.0f, 1.0f);
    }
    {
        void *vt = *(void **)(arg0 + 0x1A0);
        void (*fn)(void *, s32, f32, f32, f32, f32) = *(void (**)(void *, s32, f32, f32, f32, f32))((u8 *)vt + 0x144);
        fn(arg0 + *(s16 *)((u8 *)vt + 0x140), 1, 1.0f, 1.0f, 1.0f, 1.0f);
    }
    {
        void *vt = *(void **)(arg0 + 0x1A0);
        void (*fn)(void *, s32, f32, f32, f32, f32) = *(void (**)(void *, s32, f32, f32, f32, f32))((u8 *)vt + 0x144);
        fn(arg0 + *(s16 *)((u8 *)vt + 0x140), 2, 1.0f, 1.0f, 1.0f, 1.0f);
    }
    {
        void *vt = *(void **)(arg0 + 0x1A0);
        void (*fn)(void *, s32, f32, f32, f32, f32) = *(void (**)(void *, s32, f32, f32, f32, f32))((u8 *)vt + 0x144);
        fn(arg0 + *(s16 *)((u8 *)vt + 0x140), 3, 1.0f, 1.0f, 1.0f, 1.0f);
    }
    {
        void *vt = *(void **)(arg0 + 0x1A0);
        void (*fn)(void *, s32, f32, f32) = *(void (**)(void *, s32, f32, f32))((u8 *)vt + 0x154);
        fn(arg0 + *(s16 *)((u8 *)vt + 0x150), 0, 0.0f, 0.0f);
    }
    {
        void *vt = *(void **)(arg0 + 0x1A0);
        void (*fn)(void *, s32, f32, f32) = *(void (**)(void *, s32, f32, f32))((u8 *)vt + 0x154);
        fn(arg0 + *(s16 *)((u8 *)vt + 0x150), 1, 0.0f, 0.0f);
    }
    {
        void *vt = *(void **)(arg0 + 0x1A0);
        void (*fn)(void *, s32, f32, f32) = *(void (**)(void *, s32, f32, f32))((u8 *)vt + 0x154);
        fn(arg0 + *(s16 *)((u8 *)vt + 0x150), 2, 0.0f, 0.0f);
    }
    {
        void *vt = *(void **)(arg0 + 0x1A0);
        void (*fn)(void *, s32, f32, f32) = *(void (**)(void *, s32, f32, f32))((u8 *)vt + 0x154);
        fn(arg0 + *(s16 *)((u8 *)vt + 0x150), 3, 0.0f, 0.0f);
    }
    {
        void *vt = *(void **)(arg0 + 0x1A0);
        void (*fn)(void *, s32, f32, f32) = *(void (**)(void *, s32, f32, f32))((u8 *)vt + 0x15C);
        fn(arg0 + *(s16 *)((u8 *)vt + 0x158), 0, 0.0f, 0.0f);
    }
    {
        void *vt = *(void **)(arg0 + 0x1A0);
        void (*fn)(void *, s32, f32, f32) = *(void (**)(void *, s32, f32, f32))((u8 *)vt + 0x15C);
        fn(arg0 + *(s16 *)((u8 *)vt + 0x158), 1, 1.0f, 0.0f);
    }
    {
        void *vt = *(void **)(arg0 + 0x1A0);
        void (*fn)(void *, s32, f32, f32) = *(void (**)(void *, s32, f32, f32))((u8 *)vt + 0x15C);
        fn(arg0 + *(s16 *)((u8 *)vt + 0x158), 2, 1.0f, 1.0f);
    }
    {
        void *vt = *(void **)(arg0 + 0x1A0);
        void (*fn)(void *, s32, f32, f32) = *(void (**)(void *, s32, f32, f32))((u8 *)vt + 0x15C);
        fn(arg0 + *(s16 *)((u8 *)vt + 0x158), 3, 0.0f, 1.0f);
    }
    {
        void *vt = *(void **)(arg0 + 0x1A0);
        void (*fn)(void *, f32, f32, f32, f32) = *(void (**)(void *, f32, f32, f32, f32))((u8 *)vt + 0x294);
        fn(arg0 + *(s16 *)((u8 *)vt + 0x290), 0.0f, 0.0f, 1.0f, 1.0f);
    }
    {
        void *vt = *(void **)(arg0 + 0x1A0);
        void (*fn)(void *, s32, s32, s32, s32) = *(void (**)(void *, s32, s32, s32, s32))((u8 *)vt + 0x1F4);
        fn(arg0 + *(s16 *)((u8 *)vt + 0x1F0), 0, 0xFF, 2, 2);
    }
    {
        void *vt = *(void **)(arg0 + 0x1A0);
        void (*fn)(void *, s32) = *(void (**)(void *, s32))((u8 *)vt + 0x194);
        fn(arg0 + *(s16 *)((u8 *)vt + 0x190), 0);
    }
    {
        void *vt = *(void **)(arg0 + 0x1A0);
        void (*fn)(void *) = *(void (**)(void *))((u8 *)vt + 0x1A4);
        fn(arg0 + *(s16 *)((u8 *)vt + 0x1A0));
    }
}
