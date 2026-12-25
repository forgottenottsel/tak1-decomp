#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0024f880(s32 screen, const void *text, s32 flags);
extern void av1_fn_00250290(void);
extern void av1_fn_0025ce98(s32 view, s32 mode);
extern void av1_fn_0025cf78(void);
extern void av1_fn_002a3730(void);
extern void av1_fn_002af798(void *recorder, s32 pass);
extern u8 av1_g_003e5700[];
extern u8 av1_g_00440f30[];
extern u8 av1_g_00441119[];

typedef struct {
    s32 next;
    u8 pad_004[0x908];
    s32 has_view;           /* 0x90c */
    u16 view;               /* 0x910 */
} Recorder;

typedef struct {
    u8 pad_00[0x10];
    s32 active;             /* 0x10 */
    u8 pad_14[0x18];
    u8 on;                  /* 0x2c */
    u8 pad_2d[7];
    s32 stats;              /* 0x34 */
    u8 pad_38[0x40];
    s32 frame;              /* 0x78 */
} Pool;

typedef struct {
    u8 pad_00[0x34];
    u8 clear_text[4];       /* 0x34 */
    s32 clear_screen;       /* 0x38 */
} Setup;

#define POOL ((Pool *)(void *)av1_g_00440f30)
#define SETUP ((Setup *)(void *)av1_g_003e5700)
#define RECORDER(p) ((Recorder *)PS2_PTR(p))

/* Draws a frame: first the recorders with a view of their own, then the others into the main view. */
void func_002ADF80(void) {
    if (POOL->on) {
        POOL->frame++;
        if (POOL->active == 0 && av1_g_00441119[0] == 0) {
            av1_fn_0024f880(SETUP->clear_screen, SETUP->clear_text, 0);
        } else {
            s32 node;
            s32 any;
            av1_fn_002a3730();
            any = 0;
            for (node = POOL->active; node != 0; node = RECORDER(node)->next) {
                if (RECORDER(node)->has_view == 1) {
                    av1_fn_0025ce98(RECORDER(node)->view, 0);
                    av1_fn_002af798(RECORDER(node), 0);
                    av1_fn_0025cf78();
                    any = 1;
                }
            }
            if (any) av1_fn_00250290();
            for (node = POOL->active; node != 0; node = RECORDER(node)->next) {
                if (RECORDER(node)->has_view == 0) av1_fn_002af798(RECORDER(node), 0);
            }
            POOL->stats = 0;
        }
    }
}
