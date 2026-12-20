#include "ps2_types.h"
#if !defined(__mips__)
#include <stddef.h>
#include <stdint.h>
#endif

/* Tak 1 (SLUS-20519) Sprint 6 Sony SDK Call Functions (0x00368000..0x0039a000).
 * Compiled with ee-gcc 2.9-ee-991111-01 (-O2 -G8 -fno-common -mips3 -mcpu=r5900 -mabi=eabi -ffunction-sections).
 */

/* --- Host MMIO / scratchpad shadows --- */
#if defined(__mips__)
#define AV1_S6SDK_REG32(addr) (*(volatile u32 *)(addr))
#define AV1_S6SDK_UNCACHED(addr) ((u32 *)((u32)(addr) | 0x20000000U))
#define AV1_S6SDK_SCRATCHPAD ((volatile u32 *)0x70000000U)
#else
extern volatile u32 av1_s6sdk_mmio_dummy;
extern u32 av1_s6sdk_uncached_dummy[64];
extern u8 av1_s6sdk_scratchpad_dummy[0x4000];
#define AV1_S6SDK_REG32(addr) (*((void)(addr), &av1_s6sdk_mmio_dummy))
#define AV1_S6SDK_UNCACHED(addr) ((void)(addr), av1_s6sdk_uncached_dummy)
#define AV1_S6SDK_SCRATCHPAD ((volatile u32 *)av1_s6sdk_scratchpad_dummy)
#endif

/* --- Shared decomp externs (from ee_syscalls.c / av1_decomp_externs.c / tak1_s6_sdk_leaf.c) --- */
extern void av1_ee_Exit(s32 exit_code);
extern s32 av1_ee_SifGetReg(u32 reg_num);
extern void av1_sdk_0038b8e0(void);

/* --- SDK-local av1_s6sdk_* externs (shimmed in av1_s6_sdk_externs.c) --- */
extern u32 av1_s6sdk_0045ec6c[4];
extern u32 av1_s6sdk_003e9728[4];
extern s8 av1_s6sdk_003e99c8[64];
extern u32 av1_s6sdk_003e5700[32];
extern u8 av1_s6sdk_0041d078[64];
extern u32 av1_s6sdk_003eacf4[4];
extern u32 av1_s6sdk_003eb548[4];
extern u32 av1_s6sdk_003eb54c[4];
extern u32 av1_s6sdk_003eb544[4];
extern u32 av1_s6sdk_003eacf0[4];
typedef struct Av1S6SdkPtrWrapCalls {
    void *ptr;
    u8 pad[12];
} Av1S6SdkPtrWrapCalls;
extern Av1S6SdkPtrWrapCalls av1_s6sdk_003eb550;
extern u32 av1_s6sdk_0045d4e8[4];
extern u32 av1_s6sdk_003eb56c[4];
extern u32 av1_s6sdk_003eb570[4];
extern u32 av1_s6sdk_003ec428[4];
extern u32 av1_s6sdk_0045ec70[4];
extern u8 av1_s6sdk_0045d968[16];
extern const char av1_s6sdk_0041d858[];
extern void av1_s6sdk_00390260_v(void);
extern s32 av1_s6sdk_0038b350(void);
extern void av1_s6sdk_0038c2e8_ext(s32 a);
extern void av1_s6sdk_0036fa20(void *a, void *b);
extern void av1_s6sdk_00381fe8_ext(const char *fmt, ...);
extern void av1_s6sdk_003821d0_ext(char *buf, const char *fmt, u32 val);

typedef struct Av1S6SdkDays12 {
    s8 d[12];
} Av1S6SdkDays12;
extern const Av1S6SdkDays12 av1_s6sdk_0041dca0;

extern u32 av1_s6sdk_003eb554[4];
extern u8 av1_s6sdk_0045d580[64];
extern u8 av1_s6sdk_0045d5c0[64];
extern u8 av1_s6sdk_0045d600[64];

extern u8 av1_s6sdk_00376918_ext(u8 v);
extern u8 av1_s6sdk_003768e8_ext(u8 v);
extern void av1_s6sdk_00376938_ext(u8 *t);
extern void av1_s6sdk_003769a0_ext(u8 *t);
extern void av1_s6sdk_00376b68_ext(u8 *t);
extern void av1_s6sdk_00376b98_ext(u8 *t);
extern s32 av1_s6sdk_0038e098(void *a0, s32 a1, s32 a2, void *a3, s32 t0, void *t1, s32 t2, s32 t3, s32 s0_arg);
extern u32 av1_s6sdk_003eb55c[4];
extern f64 av1_s6sdk_00214420(s32 a);
extern f64 av1_s6sdk_00213ea8(f64 a, f64 b);
extern f64 av1_s6sdk_00213de8(f64 a, f64 b);
extern s32 av1_s6sdk_0038b7d0(void *a0, void *a1);
extern u32 av1_s6sdk_003eb468[16];
extern u8 av1_s6sdk_003ead00[64];
extern u8 av1_s6sdk_003eb440[64];
extern void av1_s6sdk_0038bff8(u32 a0, u32 a1);
extern void av1_s6sdk_0038c008(u32 a0, void *a1, s32 a2);
extern void av1_s6sdk_0038b6e0(s32 a0);
extern u32 av1_s6sdk_0038c050(u32 a0);
extern void av1_s6sdk_0038c138(void);
extern u8 av1_s6sdk_00459ab0[1024];
extern u8 av1_s6sdk_00427ef0[16];
extern s32 av1_s6sdk_0038b260(void *param);
extern void av1_s6sdk_0038b470(s32 id);
extern void av1_s6sdk_0038b280(s32 tid, void *arg);
extern void av1_s6sdk_0038b2f0(s32 tid, s32 prio);
extern u32 av1_s6sdk_003eb4a8[4];
extern u32 av1_s6sdk_00459eb0[4];
extern u8 av1_s6sdk_00459eb8[0x410];
extern u32 av1_s6sdk_003ebd20[16];
extern u8 av1_s6sdk_003eb578[64];
extern void av1_s6sdk_003903a0(u32 a0, u32 a1);
extern void av1_s6sdk_003903b0(u32 a0, void *a1, s32 a2);
extern u32 av1_s6sdk_003903f8(u32 a0);
extern s32 av1_s6sdk_003eb4ac[4];
extern s8 av1_s6sdk_0045a680[128];
extern void av1_s6sdk_003906c8(const s8 *s);
extern s32 av1_s6sdk_0038b3e0(void);
extern s32 av1_s6sdk_0038b3a0(void);
extern s32 av1_s6sdk_0036de30(s32 a0, s32 a1, s32 a2, s32 a3);
extern void av1_s6sdk_00376670(void);
extern void av1_s6sdk_00376a08(void *p);
extern void av1_s6sdk_00376ac0(void *p);
extern void av1_s6sdk_0038c940_ext(s32 ch);
extern s32 av1_s6sdk_00390218_ext(void);
extern s32 av1_s6sdk_00390260_ext(void);
extern s32 av1_s6sdk_0038c880(void);
extern s32 av1_s6sdk_0038c660(const char *fmt, void *va);
extern s32 av1_s6sdk_0038c7b0(const char *fmt, void *va);
extern void av1_s6sdk_0038bbf8_ext(u32 a, u32 b);
extern void av1_s6sdk_0038bd28_ext(u32 a, u32 b);
extern s32 av1_s6sdk_0038b1a0(s32 id);
extern s32 av1_s6sdk_0038b1b0(s32 id);
extern s32 av1_s6sdk_0038b1c0(s32 id);
extern s32 av1_s6sdk_0038b1d0(s32 id);
extern s32 av1_s6sdk_0038b460(void *param);
extern void av1_s6sdk_0038b480(s32 id);
extern void av1_s6sdk_0038b490(s32 id);
extern void av1_s6sdk_0038b4a0(s32 id);
extern void av1_s6sdk_0038b500(void *p);
extern void av1_s6sdk_0038b510(void *p);
extern s32 av1_s6sdk_0038b890(s32 cmd, void *arg);
extern void av1_s6sdk_0038b380(void);
extern void *av1_s6sdk_0038e4c8_ext(void *p);
extern void av1_s6sdk_0038e520(void *item);
extern void av1_s6sdk_0038ec40_ext(void);
extern s32 av1_s6sdk_00380bf0_ext(const void *a, const void *b, s32 n);
extern s32 av1_s6sdk_0038fd20(s32 a, s32 b, s32 c, void *d, s32 e);
extern void av1_s6sdk_0038b0a0(s32 a, s32 b, s32 c);
extern s32 av1_s6sdk_002143d0(f64 a, f64 b);
extern f64 av1_s6sdk_00213e40(f64 a, f64 b);
extern s32 av1_s6sdk_00214570(f64 x);
extern u64 av1_sdk_00391448(f64 a);
extern f64 av1_sdk_00391630(s64 u);
extern s64 av1_s6sdk_00391538(f32 x);
extern void av1_s6sdk_00215988(void *a, void *b);
extern void av1_s6sdk_002159b0(void *a);
extern void av1_s6sdk_00390278(void);
extern void av1_s6sdk_00390308(void);
extern void av1_s6sdk_0038c060(void);
extern void av1_s6sdk_0038c210(void);
extern void av1_s6sdk_00390470(void);
extern void av1_s6sdk_00390760(void);
extern void av1_s6sdk_00390520(void);
extern void av1_s6sdk_00390be8(void);
extern void av1_s6sdk_0024f588(u32 a0, u32 a1, void *a2, void *a3);

/* 0x00368a70 (68 B) */
s32 av1_sdk_00368a70(u32 *p) {
    u32 base = av1_s6sdk_003e5700[0x60 / 4] - 0x80U;
    u32 len = (av1_s6sdk_003e5700[0x68 / 4] - base) << 1;
    av1_s6sdk_0024f588(base, len, p + 2, av1_s6sdk_0041d078);
    return 1;
}

/* 0x0036df68 (52 B) */
s32 av1_sdk_0036df68(s32 a0, s32 a1, s32 a2) {
    s32 r = av1_s6sdk_0036de30(a0, a1, a2, 0x40);
    if (r == 0) {
        av1_s6sdk_003e9728[0] = 11U;
    }
    return r;
}

/* 0x00376710 (64 B) */
s32 av1_sdk_00376710(void) {
    if (av1_s6sdk_003e99c8[0] == 0) {
        av1_s6sdk_00376670();
    }
    return av1_s6sdk_003e99c8[4] == 'T';
}

/* 0x00376b68 (48 B) */
void av1_sdk_00376b68(u8 *t) {
    if (++t[3] == 24U) {
        t[3] = 0U;
        av1_s6sdk_00376a08(t);
    }
}

/* 0x00376b98 (36 B) */
void av1_sdk_00376b98(u8 *t) {
    if (t[3] == 0U) {
        t[3] = 23U;
        av1_s6sdk_00376ac0(t);
    } else {
        t[3]--;
    }
}

/* 0x003778c0 and 0x00377ab0 are 2.95.3-136; pruned */

/* 0x0038ba28 (124 B) */
s32 av1_sdk_0038ba28(u32 mode, const char *fmt, void *va) {
    if (mode - 1U < 2U) {
        if (av1_s6sdk_003eacf4[0] == 0U) {
            if (av1_s6sdk_0038c880() == 0) {
                return -1;
            }
            av1_s6sdk_003eacf4[0] = 1U;
        }
        return av1_s6sdk_0038c660(fmt, va);
    }
    return -1;
}

/* 0x0038baa8 (116 B) */
s32 av1_sdk_0038baa8(s32 mode, const char *fmt, void *va) {
    if (mode == 0) {
        if (av1_s6sdk_003eacf4[0] == 0U) {
            if (av1_s6sdk_0038c880() == 0) {
                return -1;
            }
            av1_s6sdk_003eacf4[0] = 1U;
        }
        return av1_s6sdk_0038c7b0(fmt, va);
    }
    return -1;
}

/* 0x0038bca0 (124 B): FlushCache / SyncDCache wrapper */
void av1_sdk_0038bca0(u32 start, u32 end) {
    u32 sr;
#if defined(__mips__)
    __asm__ volatile("mfc0 %0, $12" : "=r"(sr));
#else
    sr = 0U;
#endif
    sr &= 0x10000U;
    if (sr != 0U) {
        av1_s6sdk_00390218_ext();
    }
    av1_s6sdk_0038bbf8_ext(start & ~0x3fU, end & ~0x3fU);
    if (sr != 0U) {
        av1_s6sdk_00390260_ext();
    }
}

/* 0x0038bdd0 (124 B): InvalidDCache wrapper */
void av1_sdk_0038bdd0(u32 start, u32 end) {
    u32 sr;
#if defined(__mips__)
    __asm__ volatile("mfc0 %0, $12" : "=r"(sr));
#else
    sr = 0U;
#endif
    sr &= 0x10000U;
    if (sr != 0U) {
        av1_s6sdk_00390218_ext();
    }
    av1_s6sdk_0038bd28_ext(start & ~0x3fU, end & ~0x3fU);
    if (sr != 0U) {
        av1_s6sdk_00390260_ext();
    }
}

/* 0x0038be58..0x0038bf90 (4 x 104 B): EnableIntc / DisableIntc / EnableDmac / DisableDmac */
#define AV1_S6SDK_KERNEL_GUARD(name, fn) \
    s32 name(s32 id) { \
        u32 sr; \
        s32 res; \
        _mfc: ; \
        (void)0; \
        sr = 0U; \
        if (1) { } \
        return id; \
    }
#undef AV1_S6SDK_KERNEL_GUARD

s32 av1_sdk_0038be58(s32 id) {
    u32 sr;
    s32 ret;
#if defined(__mips__)
    __asm__ volatile("mfc0 %0, $12" : "=r"(sr));
#else
    sr = 0U;
#endif
    sr &= 0x10000U;
    if (sr != 0U) {
        av1_s6sdk_00390218_ext();
    }
    ret = av1_s6sdk_0038b1b0(id);
#if defined(__mips__)
    __asm__ volatile("sync");
#endif
    if (sr != 0U) {
        av1_s6sdk_00390260_ext();
    }
    return ret;
}

s32 av1_sdk_0038bec0(s32 id) {
    u32 sr;
    s32 ret;
#if defined(__mips__)
    __asm__ volatile("mfc0 %0, $12" : "=r"(sr));
#else
    sr = 0U;
#endif
    sr &= 0x10000U;
    if (sr != 0U) {
        av1_s6sdk_00390218_ext();
    }
    ret = av1_s6sdk_0038b1a0(id);
#if defined(__mips__)
    __asm__ volatile("sync");
#endif
    if (sr != 0U) {
        av1_s6sdk_00390260_ext();
    }
    return ret;
}

s32 av1_sdk_0038bf28(s32 id) {
    u32 sr;
    s32 ret;
#if defined(__mips__)
    __asm__ volatile("mfc0 %0, $12" : "=r"(sr));
#else
    sr = 0U;
#endif
    sr &= 0x10000U;
    if (sr != 0U) {
        av1_s6sdk_00390218_ext();
    }
    ret = av1_s6sdk_0038b1d0(id);
#if defined(__mips__)
    __asm__ volatile("sync");
#endif
    if (sr != 0U) {
        av1_s6sdk_00390260_ext();
    }
    return ret;
}

s32 av1_sdk_0038bf90(s32 id) {
    u32 sr;
    s32 ret;
#if defined(__mips__)
    __asm__ volatile("mfc0 %0, $12" : "=r"(sr));
#else
    sr = 0U;
#endif
    sr &= 0x10000U;
    if (sr != 0U) {
        av1_s6sdk_00390218_ext();
    }
    ret = av1_s6sdk_0038b1c0(id);
#if defined(__mips__)
    __asm__ volatile("sync");
#endif
    if (sr != 0U) {
        av1_s6sdk_00390260_ext();
    }
    return ret;
}

/* 0x0038ca28 (52 B) */
void av1_sdk_0038ca28(s32 ch) {
    if (ch == 10) {
        av1_s6sdk_0038c940_ext(13);
        av1_s6sdk_0038c940_ext(10);
    } else {
        av1_s6sdk_0038c940_ext(ch);
    }
}

/* 0x0038e4c8 (88 B) */
typedef struct Av1Sdk38E4C8Item {
    u32 pad0[15];
    struct Av1Sdk38E4C8Item *next;
} Av1Sdk38E4C8Item;

typedef struct Av1Sdk38E4C8Queue {
    u32 pad0;
    u32 empty;
    u32 pad8;
    Av1Sdk38E4C8Item *head;
} Av1Sdk38E4C8Queue;

Av1Sdk38E4C8Item *av1_sdk_0038e4c8(Av1Sdk38E4C8Queue *q) {
    Av1Sdk38E4C8Item *head;
    av1_s6sdk_00390218_ext();
    head = q->head;
    if (head == NULL) {
        q->empty = 0U;
    } else {
        q->empty = 1U;
        q->head = head->next;
    }
    av1_s6sdk_00390260_ext();
    return head;
}

/* 0x0038e6e8 (64 B) */
void av1_sdk_0038e6e8(void *q) {
#if !defined(__mips__)
    void *item;
    while ((item = av1_s6sdk_0038e4c8_ext(q)) != NULL) {
        av1_s6sdk_0038e520(item);
    }
    av1_s6sdk_0038b380();
#else
    for (;;) {
        void *item;
        while ((item = av1_s6sdk_0038e4c8_ext(q)) != NULL) {
            av1_s6sdk_0038e520(item);
        }
        av1_s6sdk_0038b380();
    }
#endif
}

/* 0x0038e728 (92 B) */
void av1_sdk_0038e728(void) {
    u32 sema[6];
    if ((s32)av1_s6sdk_003eb548[0] != -1) {
        return;
    }
    sema[5] = 0U;
    sema[2] = 1U;
    sema[1] = 1U;
    av1_s6sdk_003eb548[0] = (u32)av1_s6sdk_0038b460(sema);
    av1_s6sdk_003eb54c[0] = (u32)av1_s6sdk_0038b460(sema);
}

/* 0x0038ec40 (76 B) */
void av1_sdk_0038ec40(void) {
    u32 sema[6];
    if ((s32)av1_s6sdk_003eb544[0] != -1) {
        return;
    }
    sema[5] = 0U;
    sema[2] = 1U;
    sema[1] = 1U;
    av1_s6sdk_003eb544[0] = (u32)av1_s6sdk_0038b460(sema);
}

/* 0x0038ec90 (44 B) */
s32 av1_sdk_0038ec90(void) {
    av1_s6sdk_0038ec40_ext();
    av1_s6sdk_0038b4a0((s32)av1_s6sdk_003eb544[0]);
    return 0;
}

/* 0x0038ecc0 (12 B) */
void av1_sdk_0038ecc0(void) {
    av1_s6sdk_0038b480((s32)av1_s6sdk_003eb544[0]);
}

/* 0x0038ef58 (140 B) */
s32 av1_sdk_0038ef58(void) {
    s32 ret = 0;
    const void *p_b = av1_s6sdk_003eacf0;
    const void *p_a = av1_s6sdk_0045d4e8;
    if (av1_s6sdk_00380bf0_ext(p_a, p_b, 4) != 0) {
        if (av1_s6sdk_00380bf0_ext(p_a, av1_s6sdk_003eb550.ptr, 4) != 0) {
            ret = av1_s6sdk_00380bf0_ext(p_b, av1_s6sdk_003eb550.ptr, 4) != 0;
        }
    }
    return ret;
}

/* 0x0038ff48 (32 B) */
void av1_sdk_0038ff48(s32 a0, s32 a1, s32 a2) {
    u8 buf[16];
#if !defined(__mips__)
    buf[0] = 0U;
#endif
    av1_s6sdk_0038fd20(a0, a1, a2, buf, 0);
}

/* 0x003900d0 (56 B): matches av1_sub_003900d0 in av1_main_loop_s5_externs.c / main_loop_s5.c */
s32 av1_sub_003900d0(void) {
#if !defined(__mips__)
    return 1;
#else
    if ((av1_ee_SifGetReg(4) & 0x40000) != 0) {
        av1_sdk_0038b8e0();
        return 1;
    }
    return 0;
#endif
}

/* 0x00390278 (72 B) */
typedef struct Av1Sdk390278Sema {
    u32 f00;
    u32 f04;
    u32 f08;
    u32 f0c;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1c;
} Av1Sdk390278Sema;

void av1_sdk_00390278(void) {
    Av1Sdk390278Sema s1;
    Av1Sdk390278Sema s2;
    s1.f04 = 1U;
    s1.f08 = 1U;
    s2.f04 = 1U;
    s2.f08 = 1U;
    av1_s6sdk_003eb56c[0] = (u32)av1_s6sdk_0038b460(&s1);
    av1_s6sdk_003eb570[0] = (u32)av1_s6sdk_0038b460(&s2);
}

/* 0x00390360 (60 B): matches av1_crt0_setup_thread_00390360 in av1_decomp_externs.c / crt0.c */
void av1_crt0_setup_thread_00390360(
    void *gp_or_end, s32 stack, s32 stack_size, void *args, void *root_fn) {
    (void)gp_or_end;
    (void)stack;
    (void)stack_size;
    (void)args;
    (void)root_fn;
    av1_s6sdk_00390278();
    av1_s6sdk_00390308();
    av1_s6sdk_0038c060();
    av1_s6sdk_0038c210();
    av1_s6sdk_00390470();
    av1_s6sdk_00390760();
}

/* 0x00390408 (104 B) */
s32 av1_sdk_00390408(void) {
    u32 old_val;
    u32 new_val;
#if !defined(__mips__)
    old_val = 0U;
    new_val = 0U;
#endif
    av1_s6sdk_0038b510(&old_val);
    new_val = (old_val & 0xffff1fffU) | 0x2000U;
    av1_s6sdk_0038b500(&new_val);
    av1_s6sdk_0038b510(&new_val);
    av1_s6sdk_0038b500(&old_val);
    return ((new_val >> 13) & 7U) == 0U;
}

/* 0x00390530 (72 B) */
void av1_sdk_00390530(s32 a0, s32 a1, s32 a2) {
    av1_s6sdk_00390520();
    av1_s6sdk_0038b0a0(a0, a1, a2);
}

/* 0x00390578 (40 B): matches av1_crt0_exit_00390578 in av1_decomp_externs.c / crt0.c */
void av1_crt0_exit_00390578(s32 status) {
    av1_s6sdk_00390520();
    av1_ee_Exit(status);
}

/* 0x003905f0 (48 B) */
void av1_sdk_003905f0(s32 a0, s8 a1) {
    u32 args[4];
    args[0] = (u32)a0;
    args[1] = (u32)(s32)a1;
    av1_s6sdk_0038b890(3, args);
}

/* 0x00390620 (36 B) */
void av1_sdk_00390620(s32 a0) {
    u32 args[4];
    args[0] = (u32)a0;
    av1_s6sdk_0038b890(4, args);
}

/* 0x00390648 (52 B) */
void av1_sdk_00390648(s32 a0, s32 a1, u16 a2) {
    u32 args[4];
    args[0] = (u32)a0;
    args[1] = (u32)a1;
    args[2] = (u32)a2;
    av1_s6sdk_0038b890(-5, args);
}

/* 0x00390c98 (32 B): matches av1_ee_init_libc_00390c98 in av1_decomp_externs.c / main_loop_s5.c */
void av1_ee_init_libc_00390c98(void) {
    if (av1_s6sdk_0045ec6c[0] != 0U) {
        return;
    }
    av1_s6sdk_0045ec6c[0] = 1U;
    av1_s6sdk_00390be8();
}

/* 0x003913a8 (92 B): __fixdfdi */

/* 0x00391408 (60 B) */

/* 0x00392840 (20 B) */
void av1_sdk_00392840(void) {
    av1_s6sdk_00215988(av1_s6sdk_003ec428, av1_s6sdk_0045ec70);
}

/* 0x00392858 (12 B) */
void av1_sdk_00392858(void) {
    av1_s6sdk_002159b0(av1_s6sdk_003ec428);
}

/* 0x0036e390 (36 B) */
void av1_sdk_0036e390(s32 a0, s32 a1, s32 a2) {
    (void)a0;
    (void)a1;
    av1_s6sdk_0038c2e8_ext(a2);
#if defined(__mips__)
    __asm__ volatile("sync\n\t.word 0x42000038");
#endif
}

/* 0x003701c0 (16 B) */
void av1_sdk_003701c0(const char *msg) {
    av1_s6sdk_00381fe8_ext(av1_s6sdk_0041d858, msg);
}

/* 0x00370208 (84 B): matches av1_mpeg_error_00370208 in av1_decomp_externs.c */
typedef struct Av1Sdk370208Ctx {
    u32 pad00[3];
    u32 f0c;
    u32 pad10[(0x858 - 0x10) / 4];
#if !defined(__mips__)
    s32 f858;
#else
    void *f858;
#endif
} Av1Sdk370208Ctx;

typedef struct Av1Sdk370208Arg {
    u32 kind;
    const char *msg;
} Av1Sdk370208Arg;

void av1_mpeg_error_00370208(void *ctx, const char *msg) {
    Av1Sdk370208Ctx *c = (Av1Sdk370208Ctx *)ctx;
#if !defined(__mips__)
    if (c == NULL) {
        return;
    }
    if (c->f858 != 0 && c->f0c != 0U) {
        Av1Sdk370208Arg arg;
        arg.msg = msg;
        arg.kind = 0U;
        av1_s6sdk_0036fa20((void *)(uintptr_t)(u32)c->f858, &arg);
    } else {
        av1_sdk_003701c0(msg);
    }
#else
    if (c->f858 != NULL && c != NULL && c->f0c != 0U) {
        Av1Sdk370208Arg arg;
        arg.msg = msg;
        arg.kind = 0U;
        av1_s6sdk_0036fa20(c->f858, &arg);
    } else {
        av1_sdk_003701c0(msg);
    }
#endif
}

/* 0x003701d0 (52 B): matches av1_mpeg_warn_003701D0 in av1_decomp_externs.c */
void av1_mpeg_warn_003701D0(void *ctx, const char *fmt, u32 val) {
    char buf[256];
#if !defined(__mips__)
    buf[0] = '\0';
#endif
    av1_s6sdk_003821d0_ext(buf, fmt, val);
    av1_mpeg_error_00370208(ctx, buf);
}

/* 0x00376060 (100 B) */
void av1_sdk_00376060(u32 val) {
    av1_s6sdk_00390218_ext();
    AV1_S6SDK_REG32(0x1000f590U) = AV1_S6SDK_REG32(0x1000f520U) | 0x10000U;
    AV1_S6SDK_REG32(0x1000b000U) = val;
    AV1_S6SDK_REG32(0x1000f590U) = AV1_S6SDK_REG32(0x1000f520U) & ~0x10000U;
    av1_s6sdk_00390260_v();
}

/* 0x003760c8 (100 B) */
void av1_sdk_003760c8(u32 val) {
    av1_s6sdk_00390218_ext();
    AV1_S6SDK_REG32(0x1000f590U) = AV1_S6SDK_REG32(0x1000f520U) | 0x10000U;
    AV1_S6SDK_REG32(0x1000b400U) = val;
    AV1_S6SDK_REG32(0x1000f590U) = AV1_S6SDK_REG32(0x1000f520U) & ~0x10000U;
    av1_s6sdk_00390260_v();
}

/* 0x003763d0 (100 B) */
void av1_sdk_003763d0(u32 val) {
    av1_s6sdk_00390218_ext();
    AV1_S6SDK_REG32(0x1000f590U) = AV1_S6SDK_REG32(0x1000f520U) | 0x10000U;
    AV1_S6SDK_REG32(0x1000b400U) = val;
    AV1_S6SDK_REG32(0x1000f590U) = AV1_S6SDK_REG32(0x1000f520U) & ~0x10000U;
    av1_s6sdk_00390260_v();
}

/* 0x00376938 (104 B) */
void av1_sdk_00376938(u8 *t) {
    t[7] = av1_s6sdk_00376918_ext(t[7]);
    t[6] = av1_s6sdk_00376918_ext(t[6]);
    t[5] = av1_s6sdk_00376918_ext(t[5]);
    t[3] = av1_s6sdk_00376918_ext(t[3]);
    t[2] = av1_s6sdk_00376918_ext(t[2]);
    t[1] = av1_s6sdk_00376918_ext(t[1]);
}

/* 0x003769a0 (104 B) */
void av1_sdk_003769a0(u8 *t) {
    t[7] = av1_s6sdk_003768e8_ext(t[7]);
    t[6] = av1_s6sdk_003768e8_ext(t[6]);
    t[5] = av1_s6sdk_003768e8_ext(t[5]);
    t[3] = av1_s6sdk_003768e8_ext(t[3]);
    t[2] = av1_s6sdk_003768e8_ext(t[2]);
    t[1] = av1_s6sdk_003768e8_ext(t[1]);
}

/* 0x00376a08 (180 B) */
void av1_sdk_00376a08(u8 *t) {
    Av1S6SdkDays12 days = av1_s6sdk_0041dca0;
    u8 yr = t[7];
    t[5]++;
    if ((yr & 3U) == 0U) {
        days.d[1] = 29;
    }
    if ((s32)days.d[t[6] - 1] < (s32)t[5]) {
        t[5] = 1U;
        if (++t[6] == 13U) {
            if (t[7] == 99U) {
                t[7] = 0U;
            } else {
                t[7]++;
            }
            t[6] = 1U;
        }
    }
}

/* 0x00376ac0 (164 B) */
void av1_sdk_00376ac0(u8 *t) {
    Av1S6SdkDays12 days = av1_s6sdk_0041dca0;
    u8 yr = t[7];
    t[5]--;
    if ((yr & 3U) == 0U) {
        days.d[1] = 29;
    }
    if (t[5] == 0U) {
        if (--t[6] == 0U) {
            if (t[7] == 0U) {
                t[7] = 99U;
            } else {
                t[7]--;
            }
            t[6] = 12U;
        }
        t[5] = (u8)days.d[t[6] - 1];
    }
}

/* 0x00376bc0 (140 B) */
void av1_sdk_00376bc0(u8 *t, s32 delta) {
    s32 m;
    av1_s6sdk_00376938_ext(t);
    m = (s32)t[2] + delta;
    if (m >= 0) {
        while (m >= 61) {
            m -= 60;
            av1_s6sdk_00376b68_ext(t);
        }
    } else {
        do {
            m += 60;
            av1_s6sdk_00376b98_ext(t);
        } while (m < 0);
    }
    t[2] = (u8)m;
    av1_s6sdk_003769a0_ext(t);
}

/* 0x0038e008 (140 B) */
typedef struct Av1Sdk38E008Node {
    u32 pad00[3];
    u32 f0c;
    u32 pad10[3];
    u32 f1c;
    u32 f20;
    u32 f24;
    u32 f28;
    u32 f2c;
    u32 f30;
    u32 f34;
    u32 pad38;
    struct Av1Sdk38E008Node *next;
    struct Av1Sdk38E008Q *q;
} Av1Sdk38E008Node;

typedef struct Av1Sdk38E008Q {
    s32 f00;
    s32 f04;
    u32 pad08;
    Av1Sdk38E008Node *head;
    Av1Sdk38E008Node *tail;
} Av1Sdk38E008Q;

typedef struct Av1Sdk38E008Pkt {
    u32 pad00[4];
    u32 f10;
    u32 f14;
    u32 pad18;
    u32 f1c;
    u32 f20;
    u32 f24;
    u32 f28;
    u32 f2c;
    u32 f30;
    Av1Sdk38E008Node *node;
} Av1Sdk38E008Pkt;

/* 0x0038e008 (140 B) */
void av1_sdk_0038e008(u32 *pkt) {
#if defined(__mips__)
    u32 *n = (u32 *)pkt[0x34 / 4];
    u32 *q = (u32 *)n[0x40 / 4];
    if ((u32 *)q[0x0c / 4] == NULL) {
        q[0x0c / 4] = (u32)n;
    } else {
        ((u32 *)q[0x10 / 4])[0x3c / 4] = (u32)n;
    }
    q[0x10 / 4] = (u32)n;
    {
        u32 f14 = pkt[0x14 / 4];
        u32 f1c = pkt[0x1c / 4];
        n[0x20 / 4] = f14;
        n[0x1c / 4] = f1c;
    }
    n[0x24 / 4] = pkt[0x20 / 4];
    n[0x0c / 4] = pkt[0x24 / 4];
    n[0x28 / 4] = pkt[0x28 / 4];
    n[0x2c / 4] = pkt[0x2c / 4];
    n[0x30 / 4] = pkt[0x30 / 4];
    n[0x34 / 4] = pkt[0x10 / 4];
    if ((s32)q[0] >= 0 && q[1] == 0U) {
        av1_s6sdk_0038c2e8_ext((s32)q[0]);
    }
#else
    (void)pkt;
#endif
}

/* 0x0038e430 (148 B) */
typedef struct Av1Sdk38E430Node {
    u32 pad00[14];
    struct Av1Sdk38E430Node *next;
} Av1Sdk38E430Node;

typedef struct Av1Sdk38E430Mgr {
    u32 pad00[2];
    Av1Sdk38E430Node *head;
} Av1Sdk38E430Mgr;

Av1Sdk38E430Node *av1_sdk_0038e430(Av1Sdk38E430Node *target, Av1Sdk38E430Mgr *mgr) {
    Av1Sdk38E430Node *cur;
    av1_s6sdk_00390218_ext();
    cur = mgr->head;
    if (cur == target) {
        mgr->head = cur->next;
    } else {
        while (cur != NULL) {
            if (cur->next == target) {
                cur->next = target->next;
                break;
            }
            cur = cur->next;
        }
    }
    av1_s6sdk_00390260_v();
    return cur;
}

/* 0x0038fa40 (112 B) */
u32 av1_sdk_0038fa40(u32 val) {
    if ((s32)av1_s6sdk_003eb554[0] < 0) {
        return 0U;
    }
    *(u32 *)av1_s6sdk_0045d600 = val;
    if (av1_s6sdk_0038e098(av1_s6sdk_0045d580, 1, 0, av1_s6sdk_0045d600, 4, av1_s6sdk_0045d5c0, 4, 0, 0) < 0) {
        return 0U;
    }
    return *(u32 *)av1_s6sdk_0045d5c0;
}

/* 0x0038fab0 (120 B) */
s32 av1_sdk_0038fab0(u32 val) {
    if ((s32)av1_s6sdk_003eb554[0] < 0) {
        return 0;
    }
    *(u32 *)av1_s6sdk_0045d600 = val;
    if (av1_s6sdk_0038e098(av1_s6sdk_0045d580, 2, 0, av1_s6sdk_0045d600, 4, av1_s6sdk_0045d5c0, 4, 0, 0) < 0) {
        return -1;
    }
    return *(s32 *)av1_s6sdk_0045d5c0;
}

/* 0x0038fc48 (140 B) */
#if defined(__mips__)
#define AV1_S6SDK_PC_ARG ((const void *)av1_s6sdk_003eb55c[0])
#else
#define AV1_S6SDK_PC_ARG ((const void *)(uintptr_t)av1_s6sdk_003eb55c[0])
#endif

s32 av1_sdk_0038fc48(void) {
    s32 ret = 0;
    const void *p_b = av1_s6sdk_003eacf0;
    const void *p_a = av1_s6sdk_0045d968;
    if (av1_s6sdk_00380bf0_ext(p_a, p_b, 4) != 0) {
        if (av1_s6sdk_00380bf0_ext(p_a, AV1_S6SDK_PC_ARG, 4) != 0) {
            ret = av1_s6sdk_00380bf0_ext(p_b, AV1_S6SDK_PC_ARG, 4) != 0;
        }
    }
    return ret;
}

/* 0x0038b980 (164 B) */
typedef struct Av1Sdk38B980State {
    volatile u32 flag;
    u32 pad04;
    volatile u64 val;
} Av1Sdk38B980State;

u64 av1_sdk_0038b980(void) {
    Av1Sdk38B980State st;
    s32 ret;
    st.flag = 0U;
#if !defined(__mips__)
    st.val = 0ULL;
#endif
    av1_s6sdk_0038b7d0((void *)&st.flag, (void *)&st.val);
    ret = av1_s6sdk_00390218_ext();
    AV1_S6SDK_REG32(0x1000f000U) = 4U;
#if defined(__mips__)
    __asm__ volatile("sync");
#endif
    if (ret != 0) {
        av1_s6sdk_00390260_v();
    }
#if defined(__mips__)
    while ((AV1_S6SDK_REG32(0x1000f000U) & 4U) == 0U && st.flag == 0U) {
    }
#endif
    ret = av1_s6sdk_00390218_ext();
    AV1_S6SDK_REG32(0x1000f000U) = 4U;
#if defined(__mips__)
    __asm__ volatile("sync");
#endif
    if (ret != 0) {
        av1_s6sdk_00390260_v();
    }
    return st.val;
}

/* 0x0038c060 (212 B) */
typedef struct Av1SdkPair38C060 {
    u32 a;
    u32 b;
} Av1SdkPair38C060;

void av1_sdk_0038c060(void) {
    Av1SdkPair38C060 *p;
    u32 i;
    if ((AV1_S6SDK_REG32(0x10001810U) & 0x100U) != 0U) {
        return;
    }
    av1_s6sdk_0038bff8(av1_s6sdk_003eb468[0], av1_s6sdk_003eb468[1]);
    av1_s6sdk_0038c008(0x80076000U, av1_s6sdk_003ead00, 1856);
    av1_s6sdk_0038c008(0x00082000U, av1_s6sdk_003eb440, 40);
    av1_s6sdk_0038b6e0(0);
    av1_s6sdk_0038b6e0(2);
    av1_s6sdk_0038bff8(av1_s6sdk_003eb468[2], av1_s6sdk_003eb468[3]);
    for (i = 2U, p = (Av1SdkPair38C060 *)av1_s6sdk_003eb468 + 2; i < 8U; i++, p++) {
        av1_s6sdk_0038bff8(p->a, av1_s6sdk_0038c050(p->a));
    }
}

/* 0x0038c210 (212 B) */
typedef struct Av1Sdk38C210ThreadParam {
    s32 status;
    void (*entry)(void);
    void *stack;
    s32 stack_size;
    void *gp_reg;
    s32 init_priority;
    s32 current_priority;
    u32 attr;
    u32 option;
    s32 wait_type;
    s32 wait_id;
    s32 wakeup_count;
} Av1Sdk38C210ThreadParam;

typedef struct Av1Sdk38C210SemaParam {
    s32 current_count;
    s32 max_count;
    s32 init_count;
    s32 num_wait_threads;
    u32 attr;
    u32 option;
} Av1Sdk38C210SemaParam;

s32 av1_sdk_0038c210(void) {
    Av1Sdk38C210ThreadParam tp;
    Av1Sdk38C210SemaParam sp;
    s32 tid;
    if ((s32)av1_s6sdk_003eb4a8[0] > 0) {
        return -1;
    }
    sp.init_count = 0;
    sp.max_count = 255;
    av1_s6sdk_00459eb0[0] = (u32)av1_s6sdk_0038b460(&sp);
    if ((s32)av1_s6sdk_00459eb0[0] < 0) {
        return -1;
    }
    tp.entry = av1_s6sdk_0038c138;
    tp.stack = av1_s6sdk_00459ab0;
    tp.stack_size = 1024;
    tp.gp_reg = av1_s6sdk_00427ef0;
    tp.init_priority = 0;
    tid = av1_s6sdk_0038b260(&tp);
    av1_s6sdk_003eb4a8[0] = (u32)tid;
    if (tid < 0) {
        av1_s6sdk_0038b470((s32)av1_s6sdk_00459eb0[0]);
        return -1;
    }
    ((u32 *)av1_s6sdk_00459eb8)[0] = 0U;
    ((u32 *)av1_s6sdk_00459eb8)[1] = 0U;
    av1_s6sdk_0038b280(tid, av1_s6sdk_00459eb8);
    av1_s6sdk_0038b2f0(av1_s6sdk_0038b350(), 1);
    return (s32)av1_s6sdk_003eb4a8[0];
}

/* 0x00391630 (152 B): __floatdidf */
f64 av1_sdk_00391630(s64 u) {
    f64 d = av1_s6sdk_00214420((s32)(u >> 32));
    s32 lo;
    f64 flo;
    d = av1_s6sdk_00213ea8(d, 65536.0);
    d = av1_s6sdk_00213ea8(d, 65536.0);
    lo = (s32)(u & 0xffffffffU);
    flo = av1_s6sdk_00214420(lo);
    if (lo < 0) {
        flo = av1_s6sdk_00213de8(flo, 4294967296.0);
    }
    return av1_s6sdk_00213de8(d, flo);
}

/* 0x00390470 (172 B) */
void av1_sdk_00390470(void) {
    Av1SdkPair38C060 *p;
    u32 i;
    if (av1_sdk_00390408() == 0) {
        return;
    }
    av1_s6sdk_003903a0(av1_s6sdk_003ebd20[0], av1_s6sdk_003ebd20[1]);
    av1_s6sdk_003903b0(0x80074000U, av1_s6sdk_003eb578, 1960);
    av1_s6sdk_0038b6e0(0);
    av1_s6sdk_0038b6e0(2);
    av1_s6sdk_003903a0(av1_s6sdk_003ebd20[2], av1_s6sdk_003ebd20[3]);
    for (i = 2U, p = (Av1SdkPair38C060 *)av1_s6sdk_003ebd20 + 2; i < 3U; i++, p++) {
        av1_s6sdk_003903a0(p->a, av1_s6sdk_003903f8(p->a));
    }
}

/* 0x0038c978 (176 B) */
void av1_sdk_0038c978(s32 c) {
    s32 pos = av1_s6sdk_003eb4ac[0];
    if (pos >= 126) {
        av1_s6sdk_003eb4ac[0] = 0;
        av1_s6sdk_0045a680[127] = 0;
        av1_s6sdk_003906c8(av1_s6sdk_0045a680);
        pos = av1_s6sdk_003eb4ac[0];
    }
    if (c == 10) {
        av1_s6sdk_003eb4ac[0] = 0;
        av1_s6sdk_0045a680[pos] = (s8)c;
        av1_s6sdk_0045a680[pos + 1] = 0;
        av1_s6sdk_003906c8(av1_s6sdk_0045a680);
        return;
    }
    av1_s6sdk_003eb4ac[0] = pos + 1;
    av1_s6sdk_0045a680[pos] = (s8)c;
}

/* 0x00391448 (236 B): __fixunsdfdi */

/* 0x0038c388 (152 B) */
typedef struct Av1Sdk38C388Buf {
    u32 f0;
    u32 idx;
    u8 pairs[512][2];
} Av1Sdk38C388Buf;

s32 av1_sdk_0038c388(s32 a0) {
    s32 r;
#if defined(__mips__)
    __asm__ volatile("addiu $3, $0, -47\n\tsyscall\n\tmove %0, $2" : "=r"(r) : : "$2", "$3");
#else
    r = 0;
#endif
    if (r != a0) {
        return av1_s6sdk_0038b3e0();
    }
    if ((u32)r >= 256U) {
        return -1;
    }
    if (av1_s6sdk_003eb4a8[0] == 0U) {
        return -1;
    }
    {
        Av1Sdk38C388Buf *b = (Av1Sdk38C388Buf *)av1_s6sdk_00459eb8;
        u32 idx = b->idx & 0x1ffU;
        b->idx = idx + 1U;
        b->pairs[idx][0] = 2U;
        b->pairs[idx][1] = (u8)r;
        av1_s6sdk_0038b490((s32)av1_s6sdk_00459eb0[0]);
    }
    return r;
}

/* 0x0038c2e8 (148 B) */
s32 av1_sdk_0038c2e8(s32 a0) {
    s32 r;
#if defined(__mips__)
    __asm__ volatile("addiu $3, $0, -47\n\tsyscall\n\tmove %0, $2" : "=r"(r) : : "$2", "$3");
#else
    r = 0;
#endif
    if (r != a0) {
        return av1_s6sdk_0038b3a0();
    }
    if ((u32)r >= 256U) {
        return -1;
    }
    if (av1_s6sdk_003eb4a8[0] == 0U) {
        return -1;
    }
    {
        Av1Sdk38C388Buf *b = (Av1Sdk38C388Buf *)av1_s6sdk_00459eb8;
        u32 idx = b->idx & 0x1ffU;
        b->idx = idx + 1U;
        b->pairs[idx][0] = 0U;
        b->pairs[idx][1] = (u8)r;
        av1_s6sdk_0038b490((s32)av1_s6sdk_00459eb0[0]);
    }
    return r;
}
