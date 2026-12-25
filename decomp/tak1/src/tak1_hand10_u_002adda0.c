#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002ae118(void);
extern void av1_fn_002adeb8(s32 *wanted);
extern u8 av1_g_00440f30[];

typedef struct {
    u8 pad_00[0x64];
    s32 fixed[4];        /* 0x64 */
    u8 use_fixed;        /* 0x74 */
} Pool;

typedef struct {
    f32 start;
    f32 duration;
} Clip;

typedef struct {
    u8 pad_000[0x10];
    Clip clip;              /* 0x010 */
    u8 pad_018[0x8c4];
    s32 capacity[4];     /* 0x8dc */
    s32 used[4];         /* 0x8ec */
    f32 step[4];         /* 0x8fc */
} Recorder;

#define POOL ((Pool *)(void *)av1_g_00440f30)

/* Sets up the four parts of the recorder's pool. */
void func_002ADDA0(void) {
    Recorder *r = (Recorder *)PS2_PTR(av1_fn_002ae118());
    s32 i;
    if (r == 0) {
        return;
    }
    for (i = 0; i < 4; i++) {
        r->used[i] = 0;
        r->step[i] = 1.0f;
        switch (i) {
        case 0:
            r->capacity[0] = 7;
            break;
        case 3:
            r->used[3] = 1;
            r->capacity[3] = 7;
            break;
        case 1:
            r->capacity[1] = 1;
            break;
        case 2: {
            const Clip *clip = &r->clip;
            r->capacity[2] = (s32)(clip->duration * (1.0f / r->step[2] * 1.1f));
            break;
        }
        default:
            r->capacity[i] = 1;
            break;
        }
        if (POOL->use_fixed) {
            r->capacity[i] = POOL->fixed[i];
        }
    }
    av1_fn_002adeb8(r->capacity);
}
