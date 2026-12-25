#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00440f30[]; /* Renderer */
extern void av1_fn_002adc60(void);
extern s32 av1_fn_0021ca78(s32 size, s32 align, s32 flags);
extern void av1_fn_0021d098(s32 block);
extern void *av1_fn_00380e38(void *dst, s32 value, u32 len);

typedef struct {
    s32 counts[4];
} Budget;

typedef struct {
    u8 pad_00[0x38];
    s32 active;      /* 0x38 */
    u8 pad_3c[0x14];
    Budget current;  /* 0x50 */
    s32 buffer;      /* 0x60 */
    Budget budget;   /* 0x64 */
} Renderer;

#define RENDERER ((Renderer *)(void *)av1_g_00440f30)

/* Allocates a word for every item of the four kinds, and puts the new buffer to use if none was in use. */
void func_002AECA8(s32 a, s32 b, s32 c, s32 d) {
    s32 total;
    if (RENDERER->active != 0 && RENDERER->active == RENDERER->buffer) {
        RENDERER->active = 0;
        av1_fn_00380e38(&RENDERER->current, 0, sizeof(Budget));
    }
    if (RENDERER->buffer != 0) {
        av1_fn_0021d098(RENDERER->buffer);
    }
    RENDERER->buffer = 0;
    RENDERER->budget.counts[0] = a;
    RENDERER->budget.counts[1] = b;
    RENDERER->budget.counts[2] = c;
    RENDERER->budget.counts[3] = d;
    total = a + b + c + d;
    if (total != 0) {
        RENDERER->buffer = av1_fn_0021ca78(total * 4, 16, 0);
        if (RENDERER->active == 0) {
            RENDERER->active = RENDERER->buffer;
            RENDERER->current = RENDERER->budget;
            av1_fn_002adc60();
        }
    }
}
