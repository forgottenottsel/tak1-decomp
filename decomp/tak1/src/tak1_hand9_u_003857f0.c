/* Derived from newlib stdlib mallocr.c (_malloc_r), which is Doug Lea's malloc 2.6 (public domain) with newlib's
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
#define last_remainder bin_at(1)
#define set_foot(p, s) (chunk_at(p, s)->prev_size = (u32)(s))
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

/* a - b as a signed 64-bit value. */
#define size_difference(a, b) ((a) < (b) ? -(s64)((b) - (a)) : (s64)((a) - (b)))

extern void av1_fn_00383618(s32 reent); /* locks the heap */
extern void av1_fn_00383678(s32 reent); /* unlocks it */
extern void av1_fn_00385588(s32 reent, u32 nb); /* gets more memory from the system */

#define mark_in_use(p, s) (chunk_at(p, s)->size |= PREV_INUSE)

void *func_003857F0(s32 reent, u32 bytes) {
    Chunk *victim;
    u32 victim_size;
    s32 idx;
    Chunk *bin;
    Chunk *remainder;
    s64 remainder_size;
    s32 remainder_index;
    u64 block;
    s32 start;
    Chunk *fwd;
    Chunk *bck;
    Chunk *q;
    u32 nb = bytes + 19 < 31 ? 16 : (bytes + 19) & ~15U; /* with the header, a multiple of 16 */

    av1_fn_00383618(reent);

    /* Is there a block of just that size? */
    if (nb < 512 - 8) {
        idx = small_bin_index(nb);
        q = bin_at(idx);
        victim = CHUNK(q->bk);
        if (victim != q) {
            victim_size = chunk_size(victim);
            unlink(victim, bck, fwd);
            mark_in_use(victim, victim_size);
            av1_fn_00383678(reent);
            return chunk_to_mem(victim);
        }
        idx += 2; /* the next bin would leave too small a remainder */
    } else {
        idx = bin_index(nb);
        bin = bin_at(idx);
        for (victim = CHUNK(bin->bk); victim != bin; victim = CHUNK(victim->bk)) {
            victim_size = chunk_size(victim);
            remainder_size = size_difference(victim_size, nb);
            if (remainder_size >= MINSIZE) { /* too big: look at the last remainder first */
                --idx;
                break;
            } else if (remainder_size >= 0) {
                unlink(victim, bck, fwd);
                mark_in_use(victim, victim_size);
                av1_fn_00383678(reent);
                return chunk_to_mem(victim);
            }
        }
        ++idx;
    }

    /* The remainder of the last split. */
    if ((victim = CHUNK(last_remainder->fd)) != last_remainder) {
        victim_size = chunk_size(victim);
        remainder_size = size_difference(victim_size, nb);
        if (remainder_size >= MINSIZE) {
            remainder = chunk_at(victim, nb);
            victim->size = nb | PREV_INUSE;
            link_last_remainder(remainder);
            remainder->size = (u32)(remainder_size | PREV_INUSE);
            set_foot(remainder, remainder_size);
            av1_fn_00383678(reent);
            return chunk_to_mem(victim);
        }
        last_remainder->fd = last_remainder->bk = PS2_ADDR(last_remainder);
        if (remainder_size >= 0) {
            mark_in_use(victim, victim_size);
            av1_fn_00383678(reent);
            return chunk_to_mem(victim);
        }
        front_link(victim, victim_size, remainder_index, bck, fwd);
    }

    /* The bins from idx up, skipping the groups of four that are marked empty. */
    if ((block = block_of_bin(idx)) <= bin_blocks) {
        if ((block & bin_blocks) == 0) {
            idx = (idx & ~(BINS_PER_BLOCK - 1)) + BINS_PER_BLOCK;
            block <<= 1;
            while ((block & bin_blocks) == 0) {
                idx += BINS_PER_BLOCK;
                block <<= 1;
            }
        }
        for (;;) {
            start = idx;
            q = bin = bin_at(idx);
            do {
                for (victim = CHUNK(bin->bk); victim != bin; victim = CHUNK(victim->bk)) {
                    victim_size = chunk_size(victim);
                    remainder_size = size_difference(victim_size, nb);
                    if (remainder_size >= MINSIZE) { /* split it */
                        remainder = chunk_at(victim, nb);
                        victim->size = nb | PREV_INUSE;
                        unlink(victim, bck, fwd);
                        link_last_remainder(remainder);
                        remainder->size = (u32)(remainder_size | PREV_INUSE);
                        set_foot(remainder, remainder_size);
                        av1_fn_00383678(reent);
                        return chunk_to_mem(victim);
                    } else if (remainder_size >= 0) {
                        mark_in_use(victim, victim_size);
                        unlink(victim, bck, fwd);
                        av1_fn_00383678(reent);
                        return chunk_to_mem(victim);
                    }
                }
                bin = chunk_at(bin, 8);
                if (idx < 63) { /* blocks are multiples of 16, so every other small bin is empty */
                    bin = chunk_at(bin, 8);
                    ++idx;
                }
            } while ((++idx & (BINS_PER_BLOCK - 1)) != 0);

            /* Clear the group's mark if all four bins turned out empty. */
            do {
                if ((start & (BINS_PER_BLOCK - 1)) == 0) {
                    bin_blocks &= (u32)~block;
                    break;
                }
                --start;
                q = chunk_at(q, -8);
            } while (CHUNK(q->fd) == q);

            if ((block <<= 1) <= bin_blocks && block != 0) {
                while ((block & bin_blocks) == 0) {
                    idx += BINS_PER_BLOCK;
                    block <<= 1;
                }
            } else {
                break;
            }
        }
    }

    /* The top chunk, extended if it is too small. */
    remainder_size = size_difference(chunk_size(CHUNK(TOP)), nb);
    if (chunk_size(CHUNK(TOP)) < nb || remainder_size < MINSIZE) {
        av1_fn_00385588(reent, nb);
        remainder_size = size_difference(chunk_size(CHUNK(TOP)), nb);
        if (chunk_size(CHUNK(TOP)) < nb || remainder_size < MINSIZE) {
            av1_fn_00383678(reent);
            return 0;
        }
    }
    victim = CHUNK(TOP);
    victim->size = nb | PREV_INUSE;
    TOP = PS2_ADDR(chunk_at(victim, nb));
    CHUNK(TOP)->size = (u32)(remainder_size | PREV_INUSE);
    av1_fn_00383678(reent);
    return chunk_to_mem(victim);
}
