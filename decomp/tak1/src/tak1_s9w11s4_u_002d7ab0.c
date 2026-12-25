#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_s9w11s4_fn_0022ba38(void *a0, void *a1, void *a2, void *a3, s32 t0, s32 t1, void *t2);
extern void av1_s9w11s4_fn_0022b270(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7);
extern void av1_s9w11s4_fn_0022adc8(void *a0, s32 a1);
extern u8 *av1_s9w11s4_fn_0036bcd8(void);
extern void av1_s9w11s4_fn_00250308(u8 val);
extern void av1_s9w11s4_fn_002501b8(s32 a0, s32 a1);
extern void av1_s9w11s4_fn_00250198(u32 val);
extern void av1_s9w11s4_fn_002501a8(u32 val);
extern void av1_s9w11s4_fn_00250220(u8 val);
extern void av1_s9w11s4_fn_00250230(u8 val);
extern void av1_s9w11s4_fn_00250240(u8 val);
extern void av1_s9w11s4_fn_002501d0(s32 a0, s32 a1);
extern void av1_s9w11s4_fn_002501f0(u32 val);
extern void av1_s9w11s4_fn_0022a6e0(void *a0, void *fmt, ...);

extern u8 av1_s9w11s4_g_004128c0[];
extern u8 av1_s9w11s4_g_004128d8[];
extern u8 av1_s9w11s4_g_004128f8[];
extern u8 av1_s9w11s4_g_00412918[];
extern u8 av1_s9w11s4_g_00412938[];
extern u8 av1_s9w11s4_g_00412950[];
extern u8 av1_s9w11s4_g_0042a408[];
extern u8 av1_s9w11s4_g_0042a410[];
extern u8 av1_s9w11s4_g_0042a420[];
extern u8 av1_s9w11s4_g_0042a428[];
extern u8 av1_s9w11s4_g_0042a438[];
extern u8 av1_s9w11s4_g_0042a440[];
extern u8 av1_s9w11s4_g_0042a450[];
extern u8 av1_s9w11s4_g_0042a460[];
extern u8 av1_s9w11s4_g_0042a470[];

void av1_s9w11s4_002d7ab0(u8 *arg0, s32 arg1) {
    struct av1_obj_2d7ab0 {
        u8 pad0[0xc];
        u8 f0c;
        u8 pad0d[3];
        s32 f10;
        u32 f14;
        u8 f18;
        u8 f19;
        u8 pad1a[2];
        s32 f1c;
        u8 f20;
        u8 pad21[0x2b3];
        s32 f2d4;
    };
    struct av1_obj_2d7ab0 *o = (struct av1_obj_2d7ab0 *)arg0;
    u8 *v;

    if (o->f2d4 != 0 && arg1 != 0) {
        av1_s9w11s4_fn_0022ba38(PS2_PTR(o->f2d4), NULL, av1_s9w11s4_g_0042a408, &o->f0c, 0, -1, NULL);
        av1_s9w11s4_fn_0022b270((s32)(size_t)o->f2d4, 0, (s32)(size_t)av1_s9w11s4_g_0042a410, (s32)(size_t)&o->f10, 0, 0, -1, 0);
        av1_s9w11s4_fn_0022b270((s32)(size_t)o->f2d4, 0, (s32)(size_t)av1_s9w11s4_g_0042a420, (s32)(size_t)&o->f14, 0, 0, -1, 0);
        av1_s9w11s4_fn_0022ba38(PS2_PTR(o->f2d4), NULL, av1_s9w11s4_g_0042a428, &o->f18, 0, -1, NULL);
        av1_s9w11s4_fn_0022ba38(PS2_PTR(o->f2d4), NULL, av1_s9w11s4_g_0042a438, &o->f19, 0, -1, NULL);
        av1_s9w11s4_fn_0022b270((s32)(size_t)o->f2d4, 0, (s32)(size_t)av1_s9w11s4_g_0042a440, (s32)(size_t)&o->f1c, 0, 0, -1, 0);
        av1_s9w11s4_fn_0022ba38(PS2_PTR(o->f2d4), NULL, av1_s9w11s4_g_004128c0, &o->f20, 0, -1, NULL);
        av1_s9w11s4_fn_0022adc8(PS2_PTR(o->f2d4), arg1);
    }
    v = av1_s9w11s4_fn_0036bcd8();
    if (o->f19 != 0 || *(s16 *)(v + 2) == 3) {
        av1_s9w11s4_fn_00250308(0U);
    } else if (*(s16 *)(v + 2) == 2) {
        av1_s9w11s4_fn_00250308(1U);
    }
    if (o->f0c != 0) {
        if (o->f20 != 0) {
            av1_s9w11s4_fn_002501b8(0x200, 0xe0);
            av1_s9w11s4_fn_00250198(0x200U);
            av1_s9w11s4_fn_002501a8(0x1c0U);
            av1_s9w11s4_fn_00250220(1U);
            av1_s9w11s4_fn_00250230(1U);
            av1_s9w11s4_fn_00250240(o->f18);
            if (o->f2d4 != 0) {
                av1_s9w11s4_fn_0022a6e0(PS2_PTR(o->f2d4), av1_s9w11s4_g_004128d8);
            }
        } else {
            av1_s9w11s4_fn_002501b8(0x200, 0x1c0);
            av1_s9w11s4_fn_00250198(0x200U);
            av1_s9w11s4_fn_002501a8(0x1c0U);
            av1_s9w11s4_fn_00250220(1U);
            av1_s9w11s4_fn_00250230(0U);
            av1_s9w11s4_fn_00250240(o->f18);
            if (o->f2d4 != 0) {
                av1_s9w11s4_fn_0022a6e0(PS2_PTR(o->f2d4), av1_s9w11s4_g_004128f8);
            }
        }
    } else {
        av1_s9w11s4_fn_002501b8(0x200, 0xe0);
        av1_s9w11s4_fn_00250198(0x200U);
        av1_s9w11s4_fn_002501a8(0xe0U);
        av1_s9w11s4_fn_00250220(0U);
        av1_s9w11s4_fn_00250230(1U);
        if (o->f2d4 != 0) {
            av1_s9w11s4_fn_0022a6e0(PS2_PTR(o->f2d4), av1_s9w11s4_g_00412918);
        }
    }
    av1_s9w11s4_fn_002501d0(o->f10, o->f1c);
    av1_s9w11s4_fn_002501f0(o->f14);
    if (o->f2d4 != 0) {
        av1_s9w11s4_fn_0022a6e0(PS2_PTR(o->f2d4), av1_s9w11s4_g_00412938, o->f10);
        av1_s9w11s4_fn_0022a6e0(PS2_PTR(o->f2d4), av1_s9w11s4_g_00412950, o->f1c);
        av1_s9w11s4_fn_0022a6e0(PS2_PTR(o->f2d4), av1_s9w11s4_g_0042a450, o->f14);
        av1_s9w11s4_fn_0022a6e0(PS2_PTR(o->f2d4), av1_s9w11s4_g_0042a460, o->f18);
        av1_s9w11s4_fn_0022a6e0(PS2_PTR(o->f2d4), av1_s9w11s4_g_0042a470, o->f19);
    }
}
