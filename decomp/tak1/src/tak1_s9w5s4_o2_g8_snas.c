#include "ps2_types.h"

extern const char *av1_s9w5s4_fn_0038102c(const char *s, s32 c);
extern f32 av1_s9w5s4_fn_0033f728(void);
extern f32 av1_s9w5s4_fn_0033f760(void);
extern f32 av1_s9w5s4_fn_00345190(u8 *a0);
extern u8 *av1_s9w5s4_fn_0033c478(u8 *a0, s32 a1);
extern u8 *av1_s9w5s4_g_00421f38;
extern u8 av1_s9w5s4_g_00420b48[];
extern void av1_s9w5s4_fn_0033aaa8(u8 *a0, s32 a1, f32 f0);
extern void av1_s9w5s4_fn_0033bc00(u8 *a0, u8 *a1, s32 a2);
extern void av1_s9w5s4_fn_0033bfb8(u8 *a0, const char *a1);
extern void av1_s9w5s4_fn_0033bfd8(u8 *a0, f32 f0, f32 f1, f32 f2, f32 f3);
extern void av1_s9w5s4_fn_0033bff8(u8 *a0, f32 f1, f32 f2, f32 f3);
extern void av1_s9w5s4_fn_0033c520(u8 *a0, s32 a1, s32 a2, s32 a3);
extern void av1_s9w5s4_fn_0033f5a8(u8 *a0, u8 *a1);
extern void av1_s9w5s4_fn_0033f838(u8 *self, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1);
extern void av1_s9w5s4_fn_00340248(u8 *a0, f32 f0, f32 f1);
extern void av1_s9w5s4_fn_00340270(u8 *self, f32 x, f32 y);
extern void av1_s9w5s4_fn_003402e0(u8 *a0, f32 f0, f32 f1);
extern void av1_s9w5s4_fn_003402f0(u8 *a0, f32 f0, f32 f1);
extern void av1_s9w5s4_fn_00340348(u8 *self, f32 a, f32 b);
extern void av1_s9w5s4_fn_003403f0(s32 *p, s32 v);
extern void av1_s9w5s4_fn_003404c8(u8 *a0, f32 f0, f32 f1, f32 f2, f32 f3);
extern void av1_s9w5s4_fn_0038131c(char *dst, const char *src);

void av1_s9w5s4_0012d460(void *arg0, const char *arg1) {
    char sp[0x70];
    u8 *temp_s1;
    u8 *temp_s7;
    u8 *temp_s0;
    u8 *var_s0;
    u8 *var_s6;
    u8 *var_sp70;
    s32 id2;
    const char *p1;
    const char *p2;
    const char *p0;
    s32 id0;
    s32 id1;

    temp_s1 = (u8 *)arg0 + 0x807F0;
    av1_s9w5s4_fn_0033f838(temp_s1, 0, 0x12345678, 0, 1, 1);
    av1_s9w5s4_fn_003402e0(temp_s1, 0.5f, 0.5f);
    av1_s9w5s4_fn_003404c8(temp_s1, 1.0f, 1.0f, 1.0f, 1.0f);
    av1_s9w5s4_fn_00340348(temp_s1, av1_s9w5s4_fn_0033f728(), av1_s9w5s4_fn_0033f760());
    av1_s9w5s4_fn_00340270(temp_s1, 0.5f, 1.01f);
    av1_s9w5s4_fn_0033bfb8(temp_s1, arg1);
    av1_s9w5s4_fn_0033bff8(temp_s1, 30.0f, -4.0f, 0.5f);
    av1_s9w5s4_fn_0033bfd8(temp_s1, 1.0f, 1.0f, 1.0f, 1.0f);
    temp_s7 = (u8 *)arg0 + 0x868F0;
    temp_s0 = (u8 *)arg0 + 0x8B8E0;
    av1_s9w5s4_fn_0033f5a8(temp_s7, temp_s0);
    av1_s9w5s4_fn_0033f838(temp_s0, *(s32 *)((u8 *)arg0 + 0x1B0), 0x12345678, 0, 1, 1);
    av1_s9w5s4_fn_003402e0(temp_s0, 0.5f, 0.5f);
    av1_s9w5s4_fn_00340348(temp_s0, av1_s9w5s4_fn_0033f728(), av1_s9w5s4_fn_0033f760() * 0.15f);
    av1_s9w5s4_fn_00340248(temp_s0, 0.0f, 0.0f);
    av1_s9w5s4_fn_003403f0((s32 *)temp_s0, -0x96);
    av1_s9w5s4_fn_003404c8(temp_s0, 0.0f, 0.0f, 0.0f, 0.6f);
    var_s0 = av1_s9w5s4_fn_0033c478(temp_s1, 0);
    var_s6 = av1_s9w5s4_fn_0033c478(temp_s1, 1);
    var_sp70 = av1_s9w5s4_fn_0033c478(temp_s1, 2);
    if (var_s0 == NULL) {
        av1_s9w5s4_fn_0033bc00(temp_s1, av1_s9w5s4_g_00420b48, 0);
        var_s0 = av1_s9w5s4_fn_0033c478(temp_s1, 0);
    }
    if (var_s6 == NULL) {
        av1_s9w5s4_fn_0033bc00(temp_s1, av1_s9w5s4_g_00420b48, 1);
        var_s6 = av1_s9w5s4_fn_0033c478(temp_s1, 1);
    }
    if (var_sp70 == NULL) {
        av1_s9w5s4_fn_0033bc00(temp_s1, av1_s9w5s4_g_00420b48, 2);
        var_sp70 = av1_s9w5s4_fn_0033c478(temp_s1, 2);
    }
    id2 = -1;
    p0 = av1_s9w5s4_fn_0038102c(arg1, '^');
    id0 = (p0 != NULL) ? 0x16 : id2;
    p1 = av1_s9w5s4_fn_0038102c(arg1, '*');
    id1 = (p1 != NULL) ? 0x18 : id2;
    p2 = av1_s9w5s4_fn_0038102c(arg1, '+');
    if (p2 != NULL) {
        id2 = 0x17;
    }
    if (id0 == -1) {
        av1_s9w5s4_fn_0033c520(temp_s1, 0, 0, 0);
    } else {
        f32 w0;
        f32 w1;
        f32 x;
        s32 val;
        av1_s9w5s4_fn_0038131c(sp, arg1);
        sp[p0 - arg1] = 0;
        av1_s9w5s4_fn_0033bfb8(temp_s1, sp);
        w0 = av1_s9w5s4_fn_00345190(temp_s7);
        av1_s9w5s4_fn_0033bfb8(temp_s1, arg1);
        w1 = av1_s9w5s4_fn_00345190(temp_s7);
        x = av1_s9w5s4_fn_0033f728() * 0.5f;
        val = *(s32 *)(*(u8 **)(av1_s9w5s4_g_00421f38 + 0x38D8) + 0x1B0);
        x -= w1 * 0.5f;
        x += w0;
        x += 5.0f;
        av1_s9w5s4_fn_0033c520(temp_s1, 0, val, id0);
        av1_s9w5s4_fn_003402f0(var_s0 + 0x220, x - (av1_s9w5s4_fn_0033f728() * 0.5f), -215.0f);
    }
    if (id1 == -1) {
        av1_s9w5s4_fn_0033c520((u8 *)arg0 + 0x807F0, 1, 0, 0);
    } else {
        f32 w0;
        f32 w1;
        f32 x;
        s32 val;
        av1_s9w5s4_fn_0038131c(sp, arg1);
        sp[p1 - arg1] = 0;
        av1_s9w5s4_fn_0033bfb8((u8 *)arg0 + 0x807F0, sp);
        w0 = av1_s9w5s4_fn_00345190((u8 *)arg0 + 0x868F0);
        av1_s9w5s4_fn_0033bfb8((u8 *)arg0 + 0x807F0, arg1);
        w1 = av1_s9w5s4_fn_00345190((u8 *)arg0 + 0x868F0);
        x = av1_s9w5s4_fn_0033f728() * 0.5f;
        val = *(s32 *)(*(u8 **)(av1_s9w5s4_g_00421f38 + 0x38D8) + 0x1B0);
        x -= w1 * 0.5f;
        x += w0;
        x += 5.0f;
        av1_s9w5s4_fn_0033c520((u8 *)arg0 + 0x807F0, 1, val, id1);
        av1_s9w5s4_fn_003402f0(var_s6 + 0x220, x - (av1_s9w5s4_fn_0033f728() * 0.5f), -242.0f);
    }
    if (id2 == -1) {
        av1_s9w5s4_fn_0033c520((u8 *)arg0 + 0x807F0, 2, 0, 0);
    } else {
        f32 w0;
        f32 w1;
        f32 x;
        s32 val;
        av1_s9w5s4_fn_0038131c(sp, arg1);
        sp[p2 - arg1] = 0;
        av1_s9w5s4_fn_0033bfb8((u8 *)arg0 + 0x807F0, sp);
        w0 = av1_s9w5s4_fn_00345190((u8 *)arg0 + 0x868F0);
        av1_s9w5s4_fn_0033bfb8((u8 *)arg0 + 0x807F0, arg1);
        w1 = av1_s9w5s4_fn_00345190((u8 *)arg0 + 0x868F0);
        x = av1_s9w5s4_fn_0033f728() * 0.5f;
        val = *(s32 *)(*(u8 **)(av1_s9w5s4_g_00421f38 + 0x38D8) + 0x1B0);
        x -= w1 * 0.5f;
        x += w0;
        x += 5.0f;
        av1_s9w5s4_fn_0033c520((u8 *)arg0 + 0x807F0, 2, val, id2);
        av1_s9w5s4_fn_003402f0(var_sp70 + 0x220, x - (av1_s9w5s4_fn_0033f728() * 0.5f), -270.0f);
    }
    av1_s9w5s4_fn_0033aaa8((u8 *)arg0 + 0x807F0, 1, 0.0f);
}
