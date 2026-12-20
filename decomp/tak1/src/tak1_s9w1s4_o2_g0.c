#include "ps2_types.h"

extern const char *av1_s9w1s4_fn_00385460(const char *s, s32 c);
extern const char av1_s9w1s4_g_00429f60[];
extern const char av1_s9w1s4_g_00429f88[];
extern f32 av1_s9w1s4_fn_002be0f8(void *a0, s32 a1);
extern f32 av1_s9w1s4_fn_0031af28(s32 a0, f32 f12, f32 f13, s32 a1);
extern s32 av1_fn_0032d7c8(u8 *a0);
extern s32 av1_fn_00381438(const char *s);
extern s32 av1_s9w1s4_fn_002be098(void *a0, s32 a1);
extern s32 av1_s9w1s4_fn_0038102c(const char *s, s32 c);
extern s32 av1_s9w1s4_fn_00381438(const char *s);
extern u8 av1_g_00429f60[];
extern u8 av1_g_00429f88[];
extern void av1_fn_001e5fb0(u8 *p0);
extern void av1_fn_001e72b8(s32 a0);
extern void av1_fn_002bdfe0(s32 a0, s32 a1, f32 f0);
extern void av1_fn_002be098(s32 a0, s32 a1);
extern void av1_fn_002be0f8(void);
extern void av1_fn_002d1ac8(u8 *self, f32 dt);
extern void av1_fn_0031af28(s32 a0, s32 a1, f32 f12);
extern void av1_fn_0031d428(s32 a0, f32 f12);
extern void av1_fn_0032ee80(s32 a0);
extern void av1_fn_00380ef8(char *dst, const char *src);
extern void av1_fn_0038102c(s32 a0, s32 a1);
extern void av1_fn_0038131c(char *dst, const char *src);
extern void av1_fn_00385460(s32 a0, s32 a1);
extern void av1_s9w1s4_fn_001e5fb0(void *p0);
extern void av1_s9w1s4_fn_001e72b8(void *p0);
extern void av1_s9w1s4_fn_002bdfe0(void *a0, s32 a1, f32 f0);
extern void av1_s9w1s4_fn_002d1ac8(u8 *self, f32 dt);
extern void av1_s9w1s4_fn_0031d428(u8 *a0);
extern void av1_s9w1s4_fn_0032d7c8(void);
extern void av1_s9w1s4_fn_0032ee80(u8 *a0);
extern void av1_s9w1s4_fn_00380ef8(char *dst, const char *src);
extern void av1_s9w1s4_fn_0038131c(char *dst, const char *src);

void av1_s9w1s4_001e0c20(void *arg0) {
    u8 *base = (u8 *)arg0;
    u8 *temp_v1;
    u8 *temp_v0;
    s32 val;

    temp_v1 = *(u8 **)(base + 0x9C);
    *(s32 *)(temp_v1 + 0xFC4) = 3;
    *(s32 *)(temp_v1 + 0xFD0) = 0;
    if (*(u8 *)(base + 0xF8) != 0) {
        *(s32 *)(*(u8 **)(base + 0x9C) + 0xFD4) = 6;
    } else {
        temp_v0 = *(u8 **)(base + 0x9C);
        *(s32 *)(temp_v0 + 0xFD4) = 0;
        *(s32 *)(temp_v0 + 0xFD8) = 0;
    }
    av1_s9w1s4_fn_001e72b8(*(u8 **)(base + 0x9C));
    val = *(s32 *)(*(u8 **)(*(u8 **)(base + 0) + 0x3E48) + 0x320);
    if (((val ^ 0x20) == 0) || ((val ^ 0x23) == 0) || ((val ^ 0x22) == 0) ||
        ((val ^ 0x25) == 0) || ((val ^ 0x21) == 0)) {
        av1_s9w1s4_fn_001e5fb0(*(u8 **)(base + 0x9C));
    }
}
char * av1_s9w1s4_002c4a70(char *dst, const char *dir, const char *name, const char *ext) {
    const char *p;
    char *cur;

    if (dir == NULL) {
        *dst = '\0';
    } else {
        av1_s9w1s4_fn_0038131c(dst, dir);
        if (av1_s9w1s4_fn_00381438(dst) != 0 && dst[av1_s9w1s4_fn_00381438(dst) - 1] != '\\') {
            av1_s9w1s4_fn_00380ef8(dst, av1_s9w1s4_g_00429f60);
        }
    }

    av1_s9w1s4_fn_00380ef8(dst, name);

    if (ext != NULL) {
        p = av1_s9w1s4_fn_00385460(name, '\\');
        if (av1_s9w1s4_fn_0038102c(p != NULL ? p : name, '.') == 0) {
            av1_s9w1s4_fn_00380ef8(dst, av1_s9w1s4_g_00429f88);
            av1_s9w1s4_fn_00380ef8(dst, ext);
        }
    }

    for (cur = dst; *cur != '\0'; cur++) {
        if (*cur == '/') {
            *cur = '\\';
        }
    }

    return dst;
}
void av1_s9w1s4_00307e00(void *arg0, s32 arg1) {
    f32 f1 = av1_s9w1s4_fn_002be0f8(arg0, arg1);
    f32 f2 = av1_s9w1s4_fn_002be0f8(arg0, arg1);
    s32 v = av1_s9w1s4_fn_002be098(arg0, arg1);
    f32 r = av1_s9w1s4_fn_0031af28(*(s32 *)((u8 *)arg0 + 0xC8), f2, f1, v);

    av1_s9w1s4_fn_002bdfe0(arg0, arg1, r);
}
void av1_s9w1s4_0030f018(void *arg0, f32 dt) {
    u8 *base = (u8 *)arg0;
    u8 *sub;

    if (*(u8 *)(base + 0x286) != 0) {
        av1_s9w1s4_fn_0032d7c8();
        sub = base + 0x590;
        if (*sub != 0) {
            av1_s9w1s4_fn_002d1ac8(sub, dt);
            if (*(u8 *)(base + 0x590) == 0) {
                av1_s9w1s4_fn_0031d428(base);
                *(u8 *)(base + 0x574) = 0;
                av1_s9w1s4_fn_0032ee80(base);
            }
        }
    }
}
