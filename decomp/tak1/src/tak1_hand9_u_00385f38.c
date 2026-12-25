/* Derived from newlib stdlib mallocr.c (_free_r), which is Doug Lea's malloc 2.6 (public domain) with newlib's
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

#define mem_to_chunk(mem) ((Chunk *)(void *)((u8 *)(mem) - 8))
#define last_remainder bin_at(1)
#define set_foot(p, s) (chunk_at(p, s)->prev_size = (s))
#define BINS_PER_BLOCK 4
#define bin_blocks (bin_at(0)->size) /* one bit for each four bins: may hold a free block */
#define block_of_bin(i) ((u64)1 << ((i) / BINS_PER_BLOCK))
#define small_bin_index(size) ((s32)((size) >> 3))

/* Bins are exact up to 512 bytes and get wider above. */
#define bin_index(size)                                              \
    ((s32)(((size) >> 9) == 0     ? ((size) >> 3)                    \
           : ((size) >> 9) <= 4   ? 56 + ((size) >> 6)               \
           : ((size) >> 9) <= 20  ? 91 + ((size) >> 9)               \
           : ((size) >> 9) <= 84  ? 110 + ((size) >> 12)             \
           : ((size) >> 9) <= 340 ? 119 + ((size) >> 15)             \
           : ((size) >> 9) <= 1364 ? 124 + ((size) >> 18)            \
                                  : 126))

#define unlink(p, back, forward)        \
    {                                   \
        back = CHUNK((p)->bk);          \
        forward = CHUNK((p)->fd);       \
        forward->bk = PS2_ADDR(back);   \
        back->fd = PS2_ADDR(forward);   \
    }

/* Links free block p in between back and forward. */
#define link_between(p, back, forward)          \
    {                                           \
        (p)->bk = PS2_ADDR(back);               \
        (p)->fd = PS2_ADDR(forward);            \
        forward->bk = back->fd = PS2_ADDR(p);   \
    }
#define mark_bin(i) (bin_blocks = (u32)(bin_blocks | block_of_bin(i)))

/* Puts free block p of size s in its bin, keeping the large bins sorted by size. */
#define front_link(p, s, index, back, forward)             \
    {                                                      \
        if ((s) < 512) {                                   \
            index = small_bin_index(s);                    \
            mark_bin(index);                               \
            back = bin_at(index);                          \
            forward = CHUNK(back->fd);                     \
            link_between(p, back, forward);                \
        } else {                                           \
            index = bin_index(s);                          \
            back = bin_at(index);                          \
            forward = CHUNK(back->fd);                     \
            if (forward == back) {                         \
                mark_bin(index);                           \
            } else {                                       \
                while (forward != back && (s) < chunk_size(forward)) forward = CHUNK(forward->fd); \
                back = CHUNK(forward->bk);                 \
            }                                              \
            link_between(p, back, forward);                \
        }                                                  \
    }

/* The remainder of the last split is the only member of its list. */
#define link_last_remainder(p)                                       \
    {                                                                \
        last_remainder->fd = last_remainder->bk = PS2_ADDR(p);       \
        (p)->fd = (p)->bk = PS2_ADDR(last_remainder);                \
    }

extern void av1_fn_00383618(s32 reent); /* locks the heap */
extern void av1_fn_00383678(s32 reent); /* unlocks it */
extern s32 av1_fn_00386230(s32 reent, u32 pad); /* gives memory back to the system */
extern u64 av1_g_003eac50; /* size of the top chunk from which to do that */
extern u64 av1_g_003eac58; /* and how much of it to keep */

void func_00385F38(s32 reent, void *mem) {
    Chunk *p;
    u32 head;
    u32 size;
    s32 idx;
    Chunk *next;
    u32 next_size;
    u32 prev_size;
    Chunk *bck;
    Chunk *fwd;
    s32 is_remainder;

    if (mem == 0) return;
    av1_fn_00383618(reent);

    p = mem_to_chunk(mem);
    head = p->size;
    size = head & ~PREV_INUSE;
    next = chunk_at(p, size);
    next_size = chunk_size(next);

    if (next == CHUNK(TOP)) { /* merge into the top */
        size += next_size;
        if (!(head & PREV_INUSE)) {
            prev_size = p->prev_size;
            p = chunk_at(p, -(s32)prev_size);
            size += prev_size;
            unlink(p, bck, fwd);
        }
        p->size = size | PREV_INUSE;
        TOP = PS2_ADDR(p);
        if (size >= av1_g_003eac50) av1_fn_00386230(reent, (u32)av1_g_003eac58);
        av1_fn_00383678(reent);
        return;
    }

    next->size = next_size; /* clears its PREV_INUSE */
    is_remainder = 0;

    if (!(head & PREV_INUSE)) { /* merge with the block before */
        prev_size = p->prev_size;
        p = chunk_at(p, -(s32)prev_size);
        size += prev_size;
        if (p->fd == PS2_ADDR(last_remainder)) is_remainder = 1; /* keep it the last remainder */
        else unlink(p, bck, fwd);
    }

    if (!(chunk_at(next, next_size)->size & PREV_INUSE)) { /* and with the one after */
        size += next_size;
        if (!is_remainder && next->fd == PS2_ADDR(last_remainder)) {
            is_remainder = 1;
            link_last_remainder(p);
        } else {
            unlink(next, bck, fwd);
        }
    }

    p->size = size | PREV_INUSE;
    set_foot(p, size);
    if (!is_remainder) front_link(p, size, idx, bck, fwd);
    av1_fn_00383678(reent);
}
