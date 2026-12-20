#include "ps2_types.h"

extern u32 av1_s8as_003e72f0[64];
extern s32 av1_s8as_0042a900[4];
extern u64 av1_s8as_0042bb68;
extern u64 av1_s8as_0042bb70;
extern u64 av1_s8as_0042bb78;
extern u64 av1_s8as_0042bb80;

extern s32 av1_s8as_0021ca78(s32 a0, s32 a1, s32 a2);
extern void av1_s8as_0021d098(void *p);
extern void av1_s8as_0021d2b8(void *p);
extern s32 av1_s8as_0034cdc0(void *a0, s32 a1);
extern void av1_s8as_0034eef8(void *p);
extern void av1_s8as_0034f3c0(void *p);
extern void av1_s8as_0034f4f8(s32 a0);
extern void av1_s8as_00357a40(void *a0, u32 a1);
extern s32 av1_s8as_00357d80(s32 a0);
extern void av1_s8as_003590d8(void *a0, void *a1);
extern void av1_s8as_00359e58(void *a0, s32 a1);
extern void av1_s8as_0035bd00(s32 a0);
extern s32 av1_s8as_0035be30(s32 a0);
extern void av1_s8as_0035c078(s32 a0);
extern s32 av1_s8as_0035d9e8(s32 a0);
extern void av1_s8as_0035e2e0(s32 a0);
extern void av1_s8as_003608e0(s32 a0);
extern void av1_s8as_00361108(s32 a0);
extern void av1_s8as_00361ae0(s32 a0);
extern void av1_s8as_00361ea0(void);

#if !defined(__mips__)
#include <string.h>
static inline s32 av1_s8as_rd_s32_o0(const void *b, s32 o) {
    s32 v;
    memcpy(&v, (const u8 *)b + o, sizeof(v));
    return v;
}
static inline void av1_s8as_wr_s32_o0(void *b, s32 o, s32 v) {
    memcpy((u8 *)b + o, &v, sizeof(v));
}
static inline void av1_s8as_wr_u32_o0(void *b, s32 o, u32 v) {
    memcpy((u8 *)b + o, &v, sizeof(v));
}
#endif

/* 0x00356970 (124B) */
s32 av1_s8as_00356970(register u8 *self) {
    av1_s8as_0034f3c0(self + 0xca4);
    av1_s8as_00361ea0();
    while (!av1_s8as_00357d80(1)) {
    }
    return 1;
}

/* 0x003569f0 (120B) */
s32 av1_s8as_003569f0(register u8 *self, s32 a1, s8 a2) {
    (void)a1;
    (void)a2;
#if defined(__mips__)
    {
        register u8 *vt = *(u8 **)(self + 0x20) + 0x30;
        (*(void (**)(u8 *, s32))(vt + 4))(self + *(s16 *)vt, *(s32 *)(self + 8));
    }
#else
    (void)self;
#endif
    return 1;
}

/* 0x00356a68 (116B) */
s32 av1_s8as_00356a68(register u8 *self, s32 a1) {
    if (!av1_s8as_0034cdc0(self, a1)) {
        return 0;
    }
#if defined(__mips__)
    av1_s8as_0034f4f8(*(s32 *)(self + 8));
#else
    av1_s8as_0034f4f8(av1_s8as_rd_s32_o0(self, 8));
#endif
    return 1;
}

/* 0x003576a8 (44B) */
void av1_s8as_003576a8(register u8 *self) {
#if defined(__mips__)
    *(s32 *)(self + 0x3c) = 1;
#else
    av1_s8as_wr_s32_o0(self, 0x3c, 1);
#endif
}

/* 0x00357778 (92B) */
void av1_s8as_00357778(register u8 *self) {
#if defined(__mips__)
    av1_s8as_00357a40(self, av1_s8as_003e72f0[*(s32 *)(self + 0x3c) * 4]);
#else
    av1_s8as_00357a40(self, av1_s8as_003e72f0[av1_s8as_rd_s32_o0(self, 0x3c) * 4]);
#endif
}

/* 0x003579c0 (84B) */
void av1_s8as_003579c0(register u8 *self) {
    av1_s8as_003608e0(0);
    av1_s8as_003608e0(1);
    self[0x2c] = 1;
}

/* 0x00357a18 (40B) */
void av1_s8as_00357a18(register u8 *self) {
    self[0x2c] = 0;
}

/* 0x00357f40 (84B) */
s32 av1_s8as_00357f40(s32 a0, s32 a1) {
    return av1_s8as_0021ca78(a1, a0, 0);
}

/* 0x00357f98 (68B) */
void av1_s8as_00357f98(void *a0) {
    if (a0 != NULL) {
        av1_s8as_0021d098(a0);
    }
}

/* 0x00358218 (116B) */
void av1_s8as_00358218(register u8 *self, s32 *a1) {
    if (*a1 == 0) {
        return;
    }
    av1_s8as_00361ae0(*a1);
    *a1 = 0;
#if defined(__mips__)
    (*(s32 *)(self + 0x5c))--;
#else
    av1_s8as_wr_s32_o0(self, 0x5c, av1_s8as_rd_s32_o0(self, 0x5c) - 1);
#endif
}

/* 0x00358858 (120B) */
u8 av1_s8as_00358858(register u8 *self, s32 a1) {
    (void)self;
    if (a1 == 0xffff) {
        return 0;
    }
    return (u8)((u32)(~av1_s8as_0035be30(a1)) >> 31);
}

/* 0x00358cf8 (116B) */
void av1_s8as_00358cf8(s32 a0) {
    if (a0 < 0) {
        return;
    }
    if (av1_s8as_0042a900[0] != 0) {
        av1_s8as_00361108(a0);
    }
    av1_s8as_0035e2e0(a0);
    av1_s8as_00357d80(1);
}

/* 0x00359270 (104B) */
void av1_s8as_00359270(register u8 *self, void *a1) {
    struct Av1S8As9270 {
        u8 pad[0x1c];
        s32 f1c;
    };
#if defined(__mips__)
    av1_s8as_0035bd00(((struct Av1S8As9270 *)a1)->f1c);
    av1_s8as_0035c078(((struct Av1S8As9270 *)a1)->f1c);
#else
    av1_s8as_0035bd00(av1_s8as_rd_s32_o0(a1, 0x1c));
    av1_s8as_0035c078(av1_s8as_rd_s32_o0(a1, 0x1c));
#endif
    av1_s8as_003590d8(self, a1);
}

/* 0x003598b0 (96B) */
void av1_s8as_003598b0(register void *self, register s32 a1) {
    if (a1 & 1) {
        av1_s8as_0021d2b8(self);
        return;
    }
}

/* 0x00359910 (124B) */
void av1_s8as_00359910(register void *self, register s32 a1) {
    av1_s8as_0034f3c0(self);
    av1_s8as_00359e58(self, 2);
    if (a1 & 1) {
        av1_s8as_0021d2b8(self);
        return;
    }
}

/* 0x00359990 (48B) */
void *av1_s8as_00359990(register void *a0) {
    (void)a0;
    return &av1_s8as_0042bb68;
}

/* 0x003599c0 (48B) */
void *av1_s8as_003599c0(register void *a0) {
    (void)a0;
    return &av1_s8as_0042bb70;
}

/* 0x003599f0 (48B) */
void *av1_s8as_003599f0(register void *a0) {
    (void)a0;
    return &av1_s8as_0042bb78;
}

/* 0x00359a20 (48B) */
void *av1_s8as_00359a20(register void *a0) {
    (void)a0;
    return &av1_s8as_0042bb80;
}

/* 0x00359a50 (68B) */
u32 av1_s8as_00359a50(register void *a0, register u32 a1) {
    (void)a0;
    return a1 + (((a1 ^ 0x3fU) + 1U) & 0x3fU);
}

/* 0x00359a98 (64B) */
u8 *av1_s8as_00359a98(register u8 *self, register s32 a1) {
    struct Av1S8As9a98 {
        u32 f0;
        u32 f4;
        u8 f8;
        u32 fc;
    };
#if defined(__mips__)
    ((struct Av1S8As9a98 *)self)->f4 = 0;
    ((struct Av1S8As9a98 *)self)->f0 = 0;
    ((struct Av1S8As9a98 *)self)->f8 = (u8)a1;
    ((struct Av1S8As9a98 *)self)->fc = 0;
#else
    av1_s8as_wr_u32_o0(self, 4, 0);
    av1_s8as_wr_u32_o0(self, 0, 0);
    self[8] = (u8)a1;
    av1_s8as_wr_u32_o0(self, 12, 0);
#endif
    return self;
}

/* 0x00359ad8 (52B) */
u32 av1_s8as_00359ad8(register u32 *a0) {
    return *a0;
}

/* 0x00359f08 (60B) */
s32 av1_s8as_00359f08(register u32 *a0) {
    return *a0 == 0;
}

/* 0x0035a000 (60B) */
s32 av1_s8as_0035a000(register u32 *a0) {
    return *a0 == 0;
}

/* 0x0035a040 (52B) */
u32 av1_s8as_0035a040(register u32 *a0) {
    return *a0;
}

/* 0x0035a1d8 (108B) */
void av1_s8as_0035a1d8(register void *self, register s32 a1) {
    av1_s8as_0034eef8(self);
    if (a1 & 1) {
        av1_s8as_0021d2b8(self);
        return;
    }
}
