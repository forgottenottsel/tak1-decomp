#include "ps2_types.h"

extern f32 av1_s9w1s1_fn_00362d48(const f32 *p0);
extern s32 av1_s9w1s1_fn_0034ff40(u8 *a0, u8 *a1, f32 f0);
extern s32 av1_s9w1s1_fn_003507d0(u8 *a0, u8 *a1, f32 f0);
extern s32 av1_s9w1s1_fn_003508a0(u8 *a0, u8 *a1);
extern s32 av1_s9w1s1_fn_00362bf8(const s8 *p0);
extern const char *av1_s9w1s1_fn_00362d38(const s8 *a0);
extern u8 av1_s9w1s1_fn_00362d40(const u8 *p0);
extern char av1_s9w1s1_g_0042bf30[];
extern char av1_s9w1s1_g_0042bf38[];
extern void av1_s9w1s1_fn_00350990(void *a0, void **ptr);
extern void av1_s9w1s1_fn_00380ef8(char *dst, const char *src);
extern void av1_s9w1s1_fn_0038131c(char *dst, const char *src);

typedef struct {
    s16 delta;
    s16 pad;
    void *(*fn)(void *, const char *);
} Av1VtblSlot;

typedef struct {
    u8 *obj;
    void *f4;
    void *f8;
    u8 pad[0x38 - 0xc];
    s8 f38[1];
} Av1Arg362738;

void av1_s9w1s1_00362738(Av1Arg362738 *arg0, f32 fparg0) {
    char buf1[0x30];
    char buf2[0x30];
    const s8 *s3;

    if (arg0->obj != 0) {
        s3 = arg0->f38;
        if (av1_s9w1s1_fn_00362bf8(s3) == 0) {
            av1_s9w1s1_fn_00350990(arg0->obj, &arg0->f4);
            av1_s9w1s1_fn_00350990(arg0->obj, &arg0->f8);
            if (av1_s9w1s1_fn_00362d40((const u8 *)s3) == 0) {
                u8 *obj = arg0->obj;
                Av1VtblSlot *vt = (Av1VtblSlot *)(*(u8 **)(obj + 0x3C) + 0x10);
                obj += vt->delta;
                arg0->f4 = vt->fn(obj, av1_s9w1s1_fn_00362d38(s3));
                av1_s9w1s1_fn_003507d0(arg0->obj, (u8 *)arg0->f4, av1_s9w1s1_fn_00362d48((const f32 *)s3) * fparg0);
                av1_s9w1s1_fn_003508a0(arg0->obj, (u8 *)arg0->f4);
            } else {
                u8 *o2;
                Av1VtblSlot *vt;
                av1_s9w1s1_fn_0038131c(buf1, av1_s9w1s1_fn_00362d38(s3));
                av1_s9w1s1_fn_00380ef8(buf1, av1_s9w1s1_g_0042bf30);
                av1_s9w1s1_fn_0038131c(buf2, av1_s9w1s1_fn_00362d38(s3));
                av1_s9w1s1_fn_00380ef8(buf2, av1_s9w1s1_g_0042bf38);
                o2 = arg0->obj;
                vt = (Av1VtblSlot *)(*(u8 **)(o2 + 0x3C) + 0x10);
                arg0->f4 = vt->fn(o2 + vt->delta, buf1);
                av1_s9w1s1_fn_003507d0(arg0->obj, (u8 *)arg0->f4, av1_s9w1s1_fn_00362d48((const f32 *)s3) * fparg0);
                av1_s9w1s1_fn_0034ff40(arg0->obj, (u8 *)arg0->f8, -1.0f);
                av1_s9w1s1_fn_003508a0(arg0->obj, (u8 *)arg0->f4);
                o2 = arg0->obj;
                vt = (Av1VtblSlot *)(*(u8 **)(o2 + 0x3C) + 0x10);
                arg0->f8 = vt->fn(o2 + vt->delta, buf2);
                av1_s9w1s1_fn_003507d0(arg0->obj, (u8 *)arg0->f8, av1_s9w1s1_fn_00362d48((const f32 *)s3) * fparg0);
                av1_s9w1s1_fn_0034ff40(arg0->obj, (u8 *)arg0->f8, 1.0f);
                av1_s9w1s1_fn_003508a0(arg0->obj, (u8 *)arg0->f8);
            }
        }
    }
}
