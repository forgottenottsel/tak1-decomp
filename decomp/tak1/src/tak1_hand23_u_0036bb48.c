/* Graphics library: reset. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s16 interlace;     /* 0x00 */
    s16 video_mode;    /* 0x02 */
    s16 frame_mode;    /* 0x04 */
    u16 chip_revision; /* 0x06 */
    s32 handler;       /* 0x08: address of the vertical blank handler, or 0 */
    s32 handler_id;    /* 0x0c */
} GraphicsState;

extern void *av1_fn_0036bcd8(void);                              /* the state */
extern s32 av1_fn_0038b7a0(s32 mask);                            /* sets the interrupt mask, returns the old one */
extern s32 av1_fn_0038be58(s32 cause);                           /* turns an interrupt off */
extern void av1_fn_0038b160(s32 cause, s32 id);                  /* removes an interrupt handler */
extern void av1_fn_0038b060(s32 interlace, s32 mode, s32 frame); /* sets the video mode */

#define GS_CSR (*(volatile u64 *)PS2_PTR(0x12001000))
#define CSR_FLUSH 0x100
#define CSR_RESET 0x200
#define CSR_REVISION(csr) (((csr) >> 16) & 0xff)
#define ALL_MASKED 0xff00
#define VBLANK_START 2
enum { RESET_ALL = 0, RESET_DRAWING = 1, RESET_DISPLAY = 5 };

/* Resets the graphics chip: everything, only the drawing in progress, or only the display mode. */
void func_0036BB48(s16 reset, s16 interlace, s16 video_mode, s16 frame_mode) {
    GraphicsState *state;

    switch (reset) {
    case RESET_ALL:
        state = (GraphicsState *)av1_fn_0036bcd8();
        GS_CSR = CSR_RESET;
        state->interlace = interlace;
        state->video_mode = video_mode;
        state->chip_revision = CSR_REVISION(GS_CSR);
        av1_fn_0038b7a0(ALL_MASKED);
        state->frame_mode = frame_mode != 0;
        if (state->handler != 0) {
            av1_fn_0038be58(VBLANK_START);
            av1_fn_0038b160(VBLANK_START, state->handler_id);
            state->handler = 0;
            state->handler_id = 0;
        }
        av1_fn_0038b060(interlace & 1, video_mode & 0xff, frame_mode & 1);
        break;
    case RESET_DRAWING:
        GS_CSR = CSR_FLUSH;
        break;
    case RESET_DISPLAY:
        state = (GraphicsState *)av1_fn_0036bcd8();
        state->interlace = interlace;
        state->video_mode = video_mode;
        state->frame_mode = frame_mode != 0;
        state->chip_revision = CSR_REVISION(GS_CSR);
        av1_fn_0038b060(interlace & 1, video_mode & 0xff, frame_mode & 1);
        break;
    }
}
