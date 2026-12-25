#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 state[0x200];
} Line;

typedef struct {
    u8 state[0x580];
} Panel;

typedef struct {
    u8 pad0000[0x1a0];
    s32 methods;     /* 0x01a0 */
    u8 pad01a4[0x1c];
    u8 children[0x5f40]; /* 0x01c0 */
    Line line[8];      /* 0x6100 */
    Panel panel[4];    /* 0x7100 */
} Screen;

extern void *av1_fn_0033a858(void *screen);
extern void *av1_fn_00343a58(void *line);
extern void *av1_fn_003355d8(void *panel);
extern void av1_fn_0033f5a8(void *children, void *child);
extern u8 av1_g_00416530[];

/* Constructor. */
Screen *func_0033D9C0(Screen *screen) {
    Line *line;
    Panel *panel;
    s32 i;

    av1_fn_0033a858(screen);
    screen->methods = PS2_ADDR(av1_g_00416530);
    line = screen->line;
    for (i = 7; i != -1; i--) {
        av1_fn_00343a58(line);
        line++;
    }
    panel = screen->panel;
    for (i = 3; i != -1; i--) {
        av1_fn_003355d8(panel);
        panel++;
    }
    for (i = 0; i < 8; i++) av1_fn_0033f5a8(screen->children, &screen->line[i]);
    for (i = 0; i < 4; i++) av1_fn_0033f5a8(screen->children, &screen->panel[i]);
    return screen;
}
