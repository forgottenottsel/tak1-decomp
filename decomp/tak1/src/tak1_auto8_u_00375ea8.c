#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
typedef struct {
    u64 buf;
    s32 pad8;
    u8 *ptr;
    u32 bits;
    s32 pad14;
    u64 total;
    u8 *start;
    u8 *end;
} bitrd_t;
void func_00375EA8(bitrd_t *b, s32 n)
{
    b->buf <<= n;
    b->bits -= n;
    while (b->bits <= 56) {
        {
            b->buf |= (u64)*b->ptr++ << (56 - b->bits);
            if (b->ptr >= b->end) {
                b->ptr = b->start;
            }
            b->bits += 8;
        }
    }
    b->total += n;
}
