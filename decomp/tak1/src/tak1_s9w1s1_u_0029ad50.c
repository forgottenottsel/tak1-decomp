#include "ps2_types.h"

typedef struct {
    u16 count;
} __attribute__((packed)) Av1Hdr29AD50;

typedef struct {
    u8 pad0[2];
    u16 flags;
    s32 f4;
} __attribute__((packed)) Av1HdrB29AD50;

typedef struct {
    s32 f0;
    u32 f4;
    s32 f8;
} Av1Sym29AD50;

extern s32 av1_s9w1s1_fn_0028c0d0(void *a0);
extern void *av1_s9w1s1_fn_0028d600(s32 a0, s32 a1, s32 a2);
extern void av1_s9w1s1_fn_0028df88(void *t);
extern void *av1_s9w1s1_fn_0028e020(void *a0, s32 a1);

s32 av1_s9w1s1_0029ad50(Av1Hdr29AD50 *arg0, Av1HdrB29AD50 *arg1, Av1Hdr29AD50 **arg2, s32 *arg3) {
    u16 i;
    void *s5;
    void *s4;
    Av1Sym29AD50 *sym;

    av1_s9w1s1_fn_0028df88(arg0);
    s5 = av1_s9w1s1_fn_0028d600(0x60, av1_s9w1s1_fn_0028c0d0(arg1), 0);
    s4 = av1_s9w1s1_fn_0028d600(0x206, av1_s9w1s1_fn_0028c0d0(arg1), 0);
    av1_s9w1s1_fn_0028d600(0x207, av1_s9w1s1_fn_0028c0d0(arg1), 0);
    av1_s9w1s1_fn_0028d600(0x208, av1_s9w1s1_fn_0028c0d0(arg1), 0);
    for (i = 0; i < arg0->count; i++) {
        sym = (Av1Sym29AD50 *)av1_s9w1s1_fn_0028e020(arg0, i);
        sym->f0 = (s32)(size_t)av1_s9w1s1_fn_0028e020(s5, sym->f0);
        switch (sym->f4) {
            case 0x100:
            case 0x400:
            case 0x800:
                sym->f8 = (s32)(size_t)av1_s9w1s1_fn_0028e020(s4, sym->f8);
                break;
        }
    }
    arg1->flags &= (u16)0xfffe;
    *arg2 = arg0;
    *arg3 = arg1->f4;
    return 1;
}
