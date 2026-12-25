/* Console system library, reconstructed from the retail binary only. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad0000[0x10]; s32 open; u8 pad0014[8]; } Port;
typedef struct { Port port[2][4]; } Pads;

/* State the controller last reported. */
typedef struct {
    u8 pad0000[0x64];
    u8 mode_kind;        /* 0x64 */
    u8 pad0065;
    u8 model;            /* 0x66 */
    u8 pad0067[0xb];
    u8 valid;            /* 0x72 */
    u8 pad0073[6];
    u8 button_mask[4];   /* 0x79 */
} PadState;

extern u8 av1_g_00456b90[]; /* Pads */
extern s32 av1_fn_0036d300(s32 port, s32 slot);
#define PADS ((Pads *)(void *)av1_g_00456b90)

/* Which buttons of a controller report how hard they are pressed; 0 when it cannot tell. */
s32 func_0036D9D0(s32 port, s32 slot) {
    PadState *pad;

    if (PADS->port[port][slot].open == 0) return 0;
    pad = (PadState *)PS2_PTR(av1_fn_0036d300(port, slot));
    if (pad->valid != 1) return 0;
    if (pad->mode_kind < 2) return 0;
    if (pad->model < 2) return 0;
    return (s32)((u64)pad->button_mask[0] + ((u64)pad->button_mask[1] << 8) + ((u64)pad->button_mask[2] << 16) + ((u64)pad->button_mask[3] << 24));
}
