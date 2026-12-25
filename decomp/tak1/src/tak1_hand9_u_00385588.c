/* Derived from newlib stdlib mallocr.c (malloc_extend_top), which is Doug Lea's malloc 2.6 (public domain) with newlib's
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

#define chunk_to_mem(p) ((void *)((u8 *)(p) + 8))
#define PAGE 4096UL
#define FAILURE 0xffffffffU

extern u64 av1_g_003eac58;   /* extra room to ask for */
extern u32 av1_g_003eac60;   /* where the heap starts, FAILURE before the first request */
extern u64 av1_g_003eac68;   /* the most memory held so far */
extern u64 av1_g_003eac70;
extern s32 av1_g_003eac78[]; /* statistics; the first word is the memory held now */
extern u32 av1_fn_00389d68(s32 reent, s32 increment); /* sbrk */
extern void av1_fn_00385f38(s32 reent, void *mem);    /* free */

#define top_pad av1_g_003eac58
#define heap_base av1_g_003eac60
#define max_held av1_g_003eac68
#define max_total av1_g_003eac70
#define held av1_g_003eac78[0]

/* Extends the top chunk from the system so that nb bytes fit. */
void func_00385588(s32 reent, u32 nb) {
    u64 page = PAGE;
    u32 brk;
    s32 sbrk_size;
    s32 correction;
    u32 new_brk;
    u32 top_size;
    Chunk *old_top = CHUNK(TOP);
    u32 old_top_size = chunk_size(old_top);
    u32 old_end = (u32)PS2_ADDR(chunk_at(old_top, old_top_size));

    sbrk_size = (s32)(nb + top_pad + MINSIZE);
    if (heap_base != FAILURE) sbrk_size = (s32)(((u32)sbrk_size + (PAGE - 1)) & ~(PAGE - 1));

    brk = av1_fn_00389d68(reent, sbrk_size);
    if (brk == FAILURE || (brk < old_end && old_top != initial_top)) return;

    held += sbrk_size;

    if (brk == old_end) { /* it continues the old top */
        top_size = (u32)sbrk_size + old_top_size;
        CHUNK(TOP)->size = top_size | PREV_INUSE;
    } else {
        u32 misalign;

        if (heap_base == FAILURE) heap_base = brk;
        else held += (s32)(brk - old_end); /* someone else moved the break */

        misalign = (u32)PS2_ADDR(chunk_to_mem(PS2_PTR(brk))) & 15;
        if (misalign > 0) {
            correction = (s32)(16 - misalign);
            brk += (u32)correction;
        } else {
            correction = 0;
        }
        correction += (s32)(page - ((brk + (u32)sbrk_size) & (page - 1)));

        new_brk = av1_fn_00389d68(reent, correction);
        if (new_brk == FAILURE) return;
        held += correction;

        TOP = (s32)brk;
        top_size = new_brk - brk + (u32)correction;
        CHUNK(TOP)->size = top_size | PREV_INUSE;

        if (old_top != initial_top) {
            /* Close the old top with two dummy blocks in use, and free the rest of it. */
            if (old_top_size < MINSIZE) {
                CHUNK(TOP)->size = PREV_INUSE;
                return;
            }
            old_top_size = (old_top_size - 12) & ~15U;
            old_top->size = (old_top->size & PREV_INUSE) | old_top_size;
            chunk_at(old_top, old_top_size)->size = 4 | PREV_INUSE;
            chunk_at(old_top, old_top_size + 4)->size = 4 | PREV_INUSE;
            if (old_top_size >= MINSIZE) av1_fn_00385f38(reent, chunk_to_mem(old_top));
        }
    }

    if ((u64)held > max_held) max_held = (u64)held;
    if ((u64)held > max_total) max_total = (u64)held;
}
