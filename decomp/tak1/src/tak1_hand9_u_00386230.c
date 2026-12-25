/* Derived from newlib stdlib mallocr.c (_malloc_trim_r), which is Doug Lea's malloc 2.6 (public domain) with newlib's
 * changes, reconstructed from the retail binary. Altered source version: not the original newlib source.
 * See THIRD_PARTY_NOTICES.md. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* A block of the heap. Its size word also holds PREV_INUSE: the block before it is allocated. */
typedef struct {
    u32 prev_size; /* size of the block before, when that one is free */
    u32 size;
    s32 fd;        /* next and previous block of the same list, when free */
    s32 bk;
} Chunk;

extern s32 av1_g_003ea848[]; /* list heads; the first two words of the table are the top chunk and the bin bitmap */

#define PREV_INUSE 1U
#define SIZE_BITS 3U
#define MINSIZE 16

#define CHUNK(address) ((Chunk *)PS2_PTR(address))
#define chunk_size(p) ((p)->size & ~SIZE_BITS)
#define chunk_at(p, offset) ((Chunk *)(void *)((u8 *)(p) + (offset)))
#define bin_at(i) ((Chunk *)(void *)&av1_g_003ea848[2 * (i)])
#define TOP (bin_at(0)->fd)
#define initial_top bin_at(0)

extern void av1_fn_00383618(s32 reent); /* locks the heap */
extern void av1_fn_00383678(s32 reent); /* unlocks it */
extern u32 av1_g_003eac60;   /* where the heap starts */
extern s32 av1_g_003eac78[]; /* statistics; the first word is the memory held now */
extern u32 av1_fn_00389d68(s32 reent, s32 increment); /* sbrk */
extern u64 av1_fn_00391d30(u64 n, u64 d); /* n / d */
extern s64 av1_fn_00217278(s64 a, s64 b); /* a * b */

#define heap_base av1_g_003eac60
#define held av1_g_003eac78[0]
#define PAGE 4096UL
#define FAILURE 0xffffffffU

/* Gives whole pages of the top chunk back to the system, keeping pad bytes; 1 if any were. */
s32 func_00386230(s32 reent, u32 pad) {
    s64 top_size;
    s64 extra;
    u32 current_brk;
    u32 new_brk;

    av1_fn_00383618(reent);

    top_size = chunk_size(CHUNK(TOP));
    extra = av1_fn_00217278((s64)av1_fn_00391d30((u64)top_size - pad - MINSIZE + (PAGE - 1), PAGE) - 1, PAGE);
    if (extra < (s64)PAGE) {
        av1_fn_00383678(reent);
        return 0;
    }

    current_brk = av1_fn_00389d68(reent, 0);
    if (current_brk != (u32)TOP + (u32)top_size) { /* someone else moved the break */
        av1_fn_00383678(reent);
        return 0;
    }

    new_brk = av1_fn_00389d68(reent, (s32)-extra);
    if (new_brk == FAILURE) {
        /* It failed: find out what is left. */
        current_brk = av1_fn_00389d68(reent, 0);
        top_size = (s32)(current_brk - (u32)TOP);
        if (top_size >= MINSIZE) {
            held = (s32)(current_brk - heap_base);
            CHUNK(TOP)->size = (u32)(top_size | PREV_INUSE);
        }
        av1_fn_00383678(reent);
        return 0;
    }

    CHUNK(TOP)->size = (u32)((top_size - extra) | PREV_INUSE);
    held -= (s32)extra;
    av1_fn_00383678(reent);
    return 1;
}
