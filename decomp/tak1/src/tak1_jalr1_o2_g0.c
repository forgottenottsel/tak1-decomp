#include "ps2_types.h"

#ifndef OPENTAK_I2P
#if defined(__mips__)
#define OPENTAK_I2P(T, x) ((T)(x))
#define OPENTAK_P2I(T, x) ((T)(x))
#define OPENTAK_ADDR(x) (x)
#else
#define OPENTAK_I2P(T, x) ((T)(uintptr_t)(x))
#define OPENTAK_P2I(T, x) ((T)(uintptr_t)(x))
static inline u8 *opentak_addr_ptr(const void *p) { volatile uintptr_t v = (uintptr_t)p; return (u8 *)v; }
#define OPENTAK_ADDR(x) opentak_addr_ptr((const void *)(x))
#endif
#endif

extern s32 av1_jalr1_fn_001e0548(void *a0);
extern s32 av1_jalr1_fn_001e16b0(void *a0);
extern s32 av1_jalr1_fn_001e1768(u8 *self);
extern s32 av1_jalr1_fn_002084d0(void *, void *);
extern s32 av1_jalr1_fn_00208ca0(void *a0);
extern s32 av1_jalr1_fn_00212798(void);
extern s32 av1_jalr1_fn_0028c110(void *a0, s32 a1, s32 a2);
extern s32 av1_jalr1_fn_00350020(s32 a0);
extern s32 av1_jalr1_fn_00350740(s32 a0);
extern s32 av1_jalr1_fn_00352f70(u8 *, u32);
extern s32 av1_jalr1_fn_003534d0(const s32 *p0);
extern s32 av1_jalr1_fn_00354110(void *, s32);
extern u8 *av1_jalr1_fn_003556f8(s32);
extern u8 av1_jalr1_g_0042b920[];
extern void * av1_jalr1_fn_00343040(const char *fmt, ...);
extern void * av1_jalr1_fn_00355688(u8 *a0, s32 a1);
extern void *av1_jalr1_fn_002b8c28(s32);
extern void av1_jalr1_fn_001e17a0(u8 *self, s32 a1);
extern void av1_jalr1_fn_00353780(u8 *self, u32 a1);
extern void av1_jalr1_fn_003538e0(s32 *p0, s32 a1);

void av1_jalr1_001e0568(u8 *arg0, s32 arg1, s32 arg2) {
#if !defined(__mips__)
    (void)arg1;
#endif
    void *temp_v1;

    if (arg2 == 0) {
        temp_v1 = (*(void **)((u8 *)(arg0) + (4)));
        (*(s32 (**)(void *))((u8 *)(temp_v1) + (0x44)))(arg0 + (*(s16 *)((u8 *)(temp_v1) + (0x40))));
    }
    av1_jalr1_fn_001e0548(arg0);
}
s32 av1_jalr1_00337830(u8 *arg0, void *arg1) {
    s32 temp_v0;
    void *temp_v1;

    temp_v1 = (*(void **)((u8 *)(arg0) + (0x10)));
    (*(s32 (**)(void *))((u8 *)(temp_v1) + (0x1DC)))(arg0 + (*(s16 *)((u8 *)(temp_v1) + (0x1D8))));
    temp_v0 = av1_jalr1_fn_0028c110(arg1, 0, 0);
    (*(s32 *)((u8 *)(arg0) + (0x474))) = temp_v0;
    if (temp_v0 != 0) {
        (*(s32 *)((u8 *)(arg0) + (0x470))) = temp_v0;
    }
    return (*(s32 *)((u8 *)(arg0) + (0x474)));
}
void av1_jalr1_00343638(u8 *arg0) {
    u8 *temp_s1;
    void *temp_s1_2;
    void *temp_s2;

    temp_s1 = (*(void **)((u8 *)(arg0) + (8)));
    temp_s1_2 = temp_s1 + 0x30;
    temp_s2 = arg0 + (*(s16 *)((u8 *)(temp_s1) + (0x30)));
    (*(s32 (**)(void *, void *))((u8 *)(temp_s1_2) + (4)))(temp_s2, av1_jalr1_fn_00343040((void *)(av1_jalr1_g_0042b920), av1_jalr1_fn_00212798()));
}
void av1_jalr1_00352cd8(u8 *arg0, u32 arg1) {
    void *temp_v1;

    av1_jalr1_fn_00353780(arg0, arg1);
    if ((*(s32 *)((u8 *)(arg0) + (0x1C))) != 1) {
        (*(s32 *)((u8 *)(arg0) + (0x20))) = 0;
        return;
    }
    av1_jalr1_fn_00352f70(arg0, arg1);
    temp_v1 = (*(void **)((u8 *)(arg0) + (0x50)));
    (*(s32 (**)(u8 *))((u8 *)(temp_v1) + (0x64)))(&arg0[(*(s16 *)((u8 *)(temp_v1) + (0x60)))]);
    (*(s32 *)((u8 *)(arg0) + (0x20))) = (s32) (arg1 + (*(s32 *)(OPENTAK_I2P(u8 *, (av1_jalr1_fn_00350020(av1_jalr1_fn_003534d0((s32 *) arg0)))) + (0x1C))));
}
void av1_jalr1_001e16d0(u8 *arg0, void *arg1, s32 arg2) {
    s32 temp_a0;
    void *temp_v0;
    void *temp_v1;

    if (arg2 != 0) {
        temp_v0 = (*(void **)((u8 *)(arg0) + (0x380)));
        if (temp_v0 != NULL) {
            (*(s32 *)((u8 *)(arg1) + (0))) = (s32) (*(s32 *)((u8 *)(temp_v0) + (0x160)));
        }
        (*(s32 *)((u8 *)(arg1) + (4))) = av1_jalr1_fn_001e1768(arg0);
    } else {
        temp_a0 = (*(s32 *)((u8 *)(arg1) + (0)));
        if (temp_a0 != 0) {
            (*(void **)((u8 *)(arg0) + (0x380))) = av1_jalr1_fn_002b8c28(temp_a0);
        }
        av1_jalr1_fn_001e17a0(arg0, (*(s32 *)((u8 *)(arg1) + (4))));
        temp_v1 = (*(void **)((u8 *)(arg0) + (4)));
        (*(s32 (**)(u8 *))((u8 *)(temp_v1) + (0x44)))(&arg0[(*(s16 *)((u8 *)(temp_v1) + (0x40)))]);
    }
    av1_jalr1_fn_001e16b0(arg0);
}
void av1_jalr1_00321b70(u8 *arg0, f32 fparg0) {
    f32 temp_f1;
    f32 var_f0;
    void *temp_v0;
    void *temp_v1;

    if (((*(u8 *)((u8 *)(arg0) + (0x79))) == 0) && (temp_v1 = (*(void **)((u8 *)(arg0) + (0x7C))), ((*(s32 (**)(void *))((u8 *)(temp_v1) + (0xBC)))(arg0 + (*(s16 *)((u8 *)(temp_v1) + (0xB8)))) == 0))) {
        temp_f1 = (*(f32 *)((u8 *)(arg0) + (0x20))) - ((*(f32 *)((u8 *)(arg0) + (0x24))) * fparg0);
        (*(f32 *)((u8 *)(arg0) + (0x20))) = temp_f1;
        if (temp_f1 <= 0.0f) {
            var_f0 = 1.0f;
            goto block_5;
        }
    } else {
        temp_v0 = (*(void **)((u8 *)(arg0) + (0x7C)));
        var_f0 = (*(f32 (**)(void *, f32))((u8 *)(temp_v0) + (0x8C)))(arg0 + (*(s16 *)((u8 *)(temp_v0) + (0x88))), fparg0);
block_5:
        (*(f32 *)((u8 *)(arg0) + (0x20))) = var_f0;
    }
}
void av1_jalr1_00208cc0(u8 *arg0, void *arg1, s32 arg2) {
    s32 temp_a0;
    s32 temp_a0_2;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v1;

    if (arg2 != 0) {
        (*(s32 *)((u8 *)(arg1) + (0))) = 0;
        (*(s32 *)((u8 *)(arg1) + (4))) = 0;
        (*(f32 *)((u8 *)(arg1) + (8))) = (f32) (*(f32 *)((u8 *)(arg0) + (0x14)));
        temp_v0 = (*(void **)((u8 *)(arg0) + (0xC)));
        if (temp_v0 != NULL) {
            (*(s32 *)((u8 *)(arg1) + (0))) = (s32) (*(s32 *)((u8 *)(temp_v0) + (0x160)));
        }
        temp_v0_2 = (*(void **)((u8 *)(arg0) + (0x10)));
        if (temp_v0_2 != NULL) {
            (*(s32 *)((u8 *)(arg1) + (4))) = (s32) (*(s32 *)((u8 *)(temp_v0_2) + (0x160)));
        }
    } else {
        (*(f32 *)((u8 *)(arg0) + (0x14))) = (f32) (*(f32 *)((u8 *)(arg1) + (8)));
        temp_a0 = (*(s32 *)((u8 *)(arg1) + (0)));
        if (temp_a0 != 0) {
            (*(void **)((u8 *)(arg0) + (0xC))) = av1_jalr1_fn_002b8c28(temp_a0);
        }
        temp_a0_2 = (*(s32 *)((u8 *)(arg1) + (4)));
        if (temp_a0_2 != 0) {
            (*(void **)((u8 *)(arg0) + (0x10))) = av1_jalr1_fn_002b8c28(temp_a0_2);
        }
        av1_jalr1_fn_002084d0(arg0, (*(void **)((u8 *)(arg0) + (0xC))));
        temp_v1 = (*(void **)((u8 *)(arg0) + (4)));
        (*(s32 (**)(void *))((u8 *)(temp_v1) + (0x44)))(arg0 + (*(s16 *)((u8 *)(temp_v1) + (0x40))));
    }
    av1_jalr1_fn_00208ca0(arg0);
}
s32 av1_jalr1_002c7bb0(void *arg0) {
    s32 temp_s1;
    void *temp_a1;
    void *temp_a1_2;
    void *temp_a1_3;
    void *temp_a1_4;
    void *temp_v1;

    if ((arg0 == NULL) || (temp_v1 = (*(void **)((u8 *)(arg0) + (0x1C))), (temp_v1 == NULL)) || ((temp_s1 = (*(s32 *)((u8 *)(temp_v1) + (4))), (temp_s1 != 0x2A)) && (temp_s1 != 0x71) && (temp_s1 != 0x29A))) {
        return -2;
    }
    temp_a1 = (*(void **)((u8 *)((*(void **)((u8 *)(arg0) + (0x1C)))) + (8)));
    if (temp_a1 != NULL) {
        (*(s32 (**)(s32, void *))((u8 *)(arg0) + (0x24)))((*(s32 *)((u8 *)(arg0) + (0x28))), temp_a1);
    }
    temp_a1_2 = (*(void **)((u8 *)((*(void **)((u8 *)(arg0) + (0x1C)))) + (0x3C)));
    if (temp_a1_2 != NULL) {
        (*(s32 (**)(s32, void *))((u8 *)(arg0) + (0x24)))((*(s32 *)((u8 *)(arg0) + (0x28))), temp_a1_2);
    }
    temp_a1_3 = (*(void **)((u8 *)((*(void **)((u8 *)(arg0) + (0x1C)))) + (0x38)));
    if (temp_a1_3 != NULL) {
        (*(s32 (**)(s32, void *))((u8 *)(arg0) + (0x24)))((*(s32 *)((u8 *)(arg0) + (0x28))), temp_a1_3);
    }
    temp_a1_4 = (*(void **)((u8 *)((*(void **)((u8 *)(arg0) + (0x1C)))) + (0x30)));
    if (temp_a1_4 != NULL) {
        (*(s32 (**)(s32, void *))((u8 *)(arg0) + (0x24)))((*(s32 *)((u8 *)(arg0) + (0x28))), temp_a1_4);
    }
    (*(s32 (**)(s32, void *))((u8 *)(arg0) + (0x24)))((*(s32 *)((u8 *)(arg0) + (0x28))), (*(void **)((u8 *)(arg0) + (0x1C))));
    (*(void **)((u8 *)(arg0) + (0x1C))) = NULL;
    return ((temp_s1 ^ 0x71) != 0) ? 0 : -3;
}
s32 av1_jalr1_00353ee0(u8 *arg0, s32 arg1) {
    s32 temp_v0;
    s32 var_v0;
    void *temp_a0;
    void *temp_s1;
    void *temp_v1;

    temp_v1 = (*(void **)((u8 *)(arg0) + (0x64)));
    temp_v0 = (*(s32 (**)(void *))((u8 *)(temp_v1) + (0x14)))(arg0 + (*(s16 *)((u8 *)(temp_v1) + (0x10))));
    var_v0 = 0;
    if (temp_v0 != 0) {
        temp_s1 = av1_jalr1_fn_00355688(av1_jalr1_fn_003556f8(4), temp_v0);
        av1_jalr1_fn_00350740(arg1);
        if (temp_s1 == NULL) {
            av1_jalr1_fn_00354110(arg0, temp_v0);
            return 0;
        }
        av1_jalr1_fn_003538e0(OPENTAK_I2P(s32 *, temp_v0), OPENTAK_P2I(s32, temp_s1));
        temp_a0 = arg0 + 0x48;
        if ((*(s32 *)((u8 *)(arg0) + (0x48))) == 0) {
            (*(s32 *)((u8 *)(temp_a0) + (4))) = temp_v0;
            (*(s32 *)((u8 *)(arg0) + (0x48))) = temp_v0;
            (*(s32 *)(OPENTAK_I2P(u8 *, (temp_v0)) + (0x4C))) = 0;
            (*(s32 *)(OPENTAK_I2P(u8 *, (temp_v0)) + (0x48))) = 0;
        } else {
            (*(s32 *)(OPENTAK_I2P(u8 *, (temp_v0)) + (0x4C))) = 0;
            (*(s32 *)(OPENTAK_I2P(u8 *, (temp_v0)) + (0x48))) = (s32) (*(s32 *)((u8 *)(temp_a0) + (4)));
            (*(s32 *)(OPENTAK_I2P(u8 *, ((*(s32 *)((u8 *)(temp_a0) + (4))))) + (0x4C))) = temp_v0;
            (*(s32 *)((u8 *)(temp_a0) + (4))) = temp_v0;
        }
        var_v0 = temp_v0;
        (*(s32 *)((u8 *)(temp_a0) + (0xC))) = (s32) ((*(s32 *)((u8 *)(temp_a0) + (0xC))) + 1);
        /* Duplicate return node #7. Try simplifying control flow for better match */
        return var_v0;
    }
    return var_v0;
}
