#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021ca78(s32 size, s32 align, s32 flags);
extern void av1_fn_0021d098(s32 block);
extern void av1_fn_002adc60(void);
extern void *av1_fn_00380e38(void *dst, s32 val, u32 len);
extern u8 av1_g_00440f30[];

typedef struct {
    u8 pad_00[0x38];
    s32 buffer;          /* 0x38 */
    u8 pad_3c[0x14];
    s32 capacity[4];     /* 0x50 */
    s32 initial_buffer;  /* 0x60: not from the heap */
} Pool;

#define POOL ((Pool *)(void *)av1_g_00440f30)

/* Makes sure that each of the four parts of the pool has the capacity asked for. */
void func_002ADEB8(const s32 *wanted) {
    s32 total = 0;
    s32 grown = 0;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (wanted[i] > POOL->capacity[i]) {
            POOL->capacity[i] = wanted[i];
            grown = 1;
        }
        total += POOL->capacity[i];
    }
    if (grown) {
        if (POOL->buffer != 0 && POOL->buffer != POOL->initial_buffer) {
            av1_fn_0021d098(POOL->buffer);
        }
        total *= 4;
        POOL->buffer = av1_fn_0021ca78(total, 16, 0);
        av1_fn_00380e38(PS2_PTR(POOL->buffer), 0, (u32)total);
        av1_fn_002adc60();
    }
}
