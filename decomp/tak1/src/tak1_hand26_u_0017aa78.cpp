#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern f32 av1_g_004240a0[]; /* a very large distance */
extern s32 av1_fn_002c5ee0(void *random, s32 low, s32 high);
extern s32 av1_fn_003821d0(char *str, const char *fmt, ...);
extern s32 av1_fn_002be150(s32 thread, s32 stack, u8 *owned);
extern u8 av1_g_00423308[]; /* "%s%d" */
extern s32 av1_g_0042cdf0;
extern u8 av1_g_00444350[];
extern void av1_fn_0021d348(s32 string);
extern void av1_fn_002bdfe0(s32 thread, s32 stack, f32 value);
extern s32 av1_fn_002be098(s32 thread, s32 stack);
extern s32 av1_fn_002c4f20(u8 *scene, const char *name, s32 a2);
}

#define S32AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define QAT(p, o) (*(ps2_u128 *)PS2_PTR((p) + (o)))

static inline f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static inline f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static inline f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

static inline f32 distance_squared(const ps2_u128 *a, const ps2_u128 *b) {
    ps2_u128 one, d;
    PS2_VU0J_ACC(acc);
    s32 bits;
    f32 sum;
    PS2_VU0J_V3(sub, xyzw, d, *a, *b);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, d, d, d);
    PS2_VU0J_ADDAY_T(acc, d);
    PS2_VU0J_MADDZK_T(d, one, acc, d);
    PS2_VU0J_QMFC2(bits, d);
    PS2_FPU_MTC1(sum, bits);
    return sum;
}

/* Frees a popped string when the pop made a copy of it. */
static inline void string_release(s32 string, u8 owned) {
    if (owned) {
        if (string != 0) av1_fn_0021d348(string);
    }
}

/* Loads a vector that is not 16-byte aligned. */
static inline ps2_u128 vec_load(s32 p) {
    ps2_u128 v;
    PS2_MMI_LOAD_UNALIGNED(v, PS2_PTR(p));
    return v;
}

/* A place in the world. */
struct Point {
    ps2_u128 v;
    Point() {}
    void set(s32 marker) { v = vec_load(marker); }
};

/* A random whole number in a range, both ends included. */
static inline s32 random_between(s32 low, s32 high) { return av1_fn_002c5ee0(&av1_g_0042cdf0, low, high); }

/* Script op: pushes the position of a random marker called name1..name10, leaving out the one nearest to the calling
 * object when the flag is set. */
extern "C" void func_0017AA78(s32 thread, s32 stack) {
    u8 owns_name;
    s32 count = 0;
    s32 base = av1_fn_002be150(thread, stack, &owns_name);
    s32 skip_nearest = av1_fn_002be098(thread, stack) != 0;
    {
        Point points[10];
        char name[256];
        s32 i;

        while (count < 10) {
            av1_fn_003821d0(name, (const char *)av1_g_00423308, base, count + 1);
            s32 marker = av1_fn_002c4f20(av1_g_00444350, name, 0);
            if (marker != 0) points[count++].set(marker);
            else break;
        }
        if (skip_nearest) {
            s32 self = S32AT(thread, 0xc8);
            f32 best = av1_g_004240a0[0];
            s32 nearest = -1;
            for (i = 0; i < count; i++) {
                f32 distance = distance_squared(&points[i].v, &QAT(self, 0x40));
                if (distance < best) {
                    best = distance;
                    nearest = i;
                }
            }
            for (i = nearest + 1; i < count; i++) points[i - 1] = points[i];
            count--;
        }
        Point point = points[random_between(0, count - 1)];
        string_release(base, owns_name);
        av1_fn_002bdfe0(thread, stack, vec_x(point.v));
        av1_fn_002bdfe0(thread, stack, vec_y(point.v));
        av1_fn_002bdfe0(thread, stack, vec_z(point.v));
    }
}
