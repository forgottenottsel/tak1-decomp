#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern s32 av1_fn_002215d8(void);
extern u32 av1_fn_0021cfe8(u32 heap);
extern void *av1_fn_0021ca78(u32 size, u32 alignment, u16 tag);
extern void *malloc(__SIZE_TYPE__ size);
extern s32 av1_g_003e53cc[];
extern u32 av1_gp_00427e54; /* alignment for the next block */
extern u16 av1_gp_00427e58; /* tag for the next block */
}

/* Allocates memory for an object: takes a block from the main heap, or from malloc while there is no heap yet. */
extern "C" void *func_0021D158(u32 size) {
    void *block;
    u32 previous_heap;
    if (av1_fn_002215d8()) {
        previous_heap = av1_fn_0021cfe8(av1_g_003e53cc[0]);
        block = av1_fn_0021ca78(size, av1_gp_00427e54, av1_gp_00427e58);
        av1_gp_00427e54 = 16;
        av1_gp_00427e58 = 0;
        av1_fn_0021cfe8(previous_heap);
    } else {
        block = malloc(size);
    }
    return block;
}

/* Allocates memory for an array: takes a block from the main heap, or from malloc while there is no heap yet. */
extern "C" void *func_0021D208(u32 size) {
    void *block;
    u32 previous_heap;
    if (av1_fn_002215d8()) {
        previous_heap = av1_fn_0021cfe8(av1_g_003e53cc[0]);
        block = av1_fn_0021ca78(size, av1_gp_00427e54, av1_gp_00427e58);
        av1_gp_00427e54 = 16;
        av1_gp_00427e58 = 0;
        av1_fn_0021cfe8(previous_heap);
    } else {
        block = malloc(size);
    }
    return block;
}

enum { HEAPS = 4 };

typedef struct {
    s32 next;       /* 0x00 */
    s32 start;      /* 0x04 */
    s32 free_list;  /* 0x08 */
    s32 used_list;  /* 0x0c */
    s32 named_list; /* 0x10 */
    u8 pad14[8];
    s32 flags;      /* 0x1c */
    s32 number;     /* 0x20 */
    s32 name;       /* 0x24 */
    u16 tag;        /* 0x28 */
    u8 pad2a[0xa];
} Heap;

extern "C" {
extern u8 av1_g_00436540[]; /* the heaps */
extern s32 av1_g_0042cb24[]; /* the current heap */
extern s32 av1_g_0042cb28[]; /* heaps that are free */
extern s32 av1_g_0042cb2c[]; /* heaps in use */
}

typedef struct { Heap heaps[HEAPS]; } HeapTable;
#define HEAP (((HeapTable *)av1_g_00436540)->heaps)

/* Puts all heaps in the list of free ones. */
extern "C" void func_0021D3D8(void) {
    s32 i;
    for (i = 0; i < HEAPS; i++) {
        HEAP[i].number = i + 1;
        HEAP[i].flags = 0;
        HEAP[i].tag = 1;
        HEAP[i].name = 0;
        HEAP[i].start = 0;
        HEAP[i].free_list = 0;
        HEAP[i].used_list = 0;
        HEAP[i].named_list = 0;
        if (i == HEAPS - 1) {
            HEAP[i].next = 0;
        } else {
            HEAP[i].next = PS2_ADDR(&HEAP[i + 1]);
        }
    }
    av1_g_0042cb28[0] = PS2_ADDR(HEAP);
    av1_g_0042cb2c[0] = 0;
    av1_g_0042cb24[0] = 0;
}

/* The processor's cycle counter. */
#define CYCLES() __extension__({ u32 cycles = 0; PS2_EE_MFC0_COUNT(cycles); cycles; })

extern "C" {
extern u32 av1_gp_00427e9c;
extern void av1_fn_0021ff30(void);
}

/* Starts the time over when the cycle counter has wrapped. */
extern "C" void func_00220010(void) {
    if (CYCLES() < av1_gp_00427e9c) av1_fn_0021ff30();
}

typedef struct {
    u8 pad000[0x1d8];
    s32 value;        /* 0x1d8 */
    char name[0x40];  /* 0x1dc */
    u8 pad21c[0xc];
} Counter;

extern "C" {
extern s32 av1_gp_00427ea0; /* the counters */
extern s32 av1_gp_00427ea4; /* the slots that are in use, in order */
extern s32 av1_gp_00427ea8; /* how many there can be */
extern s32 av1_gp_00427eac;
extern u8 av1_gp_00427eb9;
extern s32 av1_g_0042cb64[];
extern s32 av1_fn_00381438(const char *text);
extern void av1_fn_00381908(char *to, const char *from, s32 size);
}

#define COUNTERS ((Counter *)PS2_PTR(av1_gp_00427ea0))
#define USED ((s32 *)PS2_PTR(av1_gp_00427ea4))

/* Names a free slot; returns 0 when it cannot be used. */
extern "C" s32 func_00220820(s32 slot, const char *name, s32 value) {
    if (!av1_gp_00427ea0) return 0;
    if (slot >= av1_gp_00427ea8) return 0;
    if (av1_fn_00381438(COUNTERS[slot].name)) return 0;
    av1_fn_00381908(COUNTERS[slot].name, name, 0x40);
    COUNTERS[slot].value = value;
    USED[av1_g_0042cb64[0]++] = slot;
    if (slot + 1 > av1_gp_00427eac) av1_gp_00427eac = slot + 1;
    av1_gp_00427eb9 = 1;
    return 1;
}

/* An inline C++ function that retail emitted out of line, unoptimised: the parameters stay in registers. */
#if defined(__mips__)
#define IN_REG register
#else
#define IN_REG
#endif

#define MIN(a, b) __extension__({ s32 result; PS2_MMI_PMINW_S32(result, a, b); result; })

/* The smaller of two numbers. */
extern "C" s32 func_00221378(IN_REG s32 a, IN_REG s32 b) {
    return MIN(a, b);
}
