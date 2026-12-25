#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad0000[0x10]; s32 open; u8 pad0014[8]; } Port;

/* State the controller last reported. */
typedef struct {
    u8 pad0000[0x30];
    u8 actuators[8][4];  /* 0x30: function, sub-function, size, current */
    u16 modes[10];       /* 0x50 */
    u8 mode_kind;        /* 0x64 */
    u8 id;               /* 0x65 */
    u8 pad0066[2];
    u8 mode_count;       /* 0x68 */
    u8 mode_index;       /* 0x69 */
    u8 actuator_count;   /* 0x6a */
    u8 pad006b[6];
    u8 request;          /* 0x71 */
    u8 valid;            /* 0x72 */
} PadState;

extern u8 av1_g_00456b90[]; /* Port [2][4] */
extern s32 av1_fn_0036d300(s32 port, s32 slot);

typedef struct { Port port[2][4]; } Pads;
#define PADS ((Pads *)(void *)av1_g_00456b90)

/* Information about the controller's modes: 1 its current id, 2 the current mode, 3 the current mode's index, 4 the mode at index
 * (or how many there are if index is -1). */
s32 func_0036D648(s32 port, s32 slot, s32 field, s32 index) {
    PadState *pad;

    if (PADS->port[port][slot].open == 0) return 0;
    pad = (PadState *)PS2_PTR(av1_fn_0036d300(port, slot));
    if (pad->valid != 1) return 0;
    if (pad->request == 2) return 0;
    switch (field) {
    case 1:
        if (pad->id == 0xf3) return 0;
        return pad->id >> 4;
    case 2:
        if (pad->mode_kind == 1) return 0;
        return pad->modes[pad->mode_index];
    case 3:
        if (pad->mode_kind == 1) return 0;
        return pad->mode_index;
    case 4:
        if (pad->mode_kind == 1) return 0;
        if (index == -1) return pad->mode_count;
        if (index < pad->mode_count) return pad->modes[index];
        break;
    }
    return 0;
}
