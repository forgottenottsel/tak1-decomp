#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_00349a50(const void *self);
extern u64 av1_fn_00212798(f32 x);
extern void av1_fn_002174f0(const char *format, ...);
extern s32 av1_fn_0034e260(void *slider, f32 value);
extern u8 av1_g_00419a20[];

typedef struct {
    u8 pad_00[0xc8];
    u8 slider[4];        /* 0xc8 */
} Control;

static __inline__ f32 clamp(f32 x, f32 low, f32 high) {
    f32 r;
    PS2_FPU_MAX_S(r, x, low);
    PS2_FPU_MIN_S(r, r, high);
    return r;
}

/* Sets the value of a control (0 to 1), and logs when it changes. */
void func_003499A8(Control *self, f32 value) {
    if (value != av1_fn_00349a50(self)) {
        av1_fn_002174f0((const char *)av1_g_00419a20, av1_fn_00212798(av1_fn_00349a50(self)), av1_fn_00212798(value));
    }
    av1_fn_0034e260(self->slider, clamp(value, 0.0f, 1.0f));
}
