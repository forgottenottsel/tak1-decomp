#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_004458c0[];       /* 0x440 per port, 0x110 per slot */
extern void av1_fn_002daac8(void *, s32);
extern s32 av1_fn_0036d3e0(s32, s32);
extern u8 av1_fn_0036d4c8(s32, s32);
extern s32 av1_fn_0036d520(s32, s32, s32, s32);
extern s32 av1_fn_0036d648(s32, s32, s32, s32);
extern s32 av1_fn_0036d780(s32, s32, s32, s32);
extern s32 av1_fn_0036d8f8(s32, s32, const void *);
extern s32 av1_fn_0036db38(s32, s32);
extern s32 av1_fn_0036db98(s32, s32);

typedef struct {
    u8 pad_0000[0x4474];
    s32 port;           /* 0x4474 */
    s32 slot;           /* 0x4478 */
    u8 has_actuators;   /* 0x447c */
    u8 pad_447d[7];
    s32 status;         /* 0x4484 */
    u8 pad_4488[8];
    s32 step;           /* 0x4490 */
} Pad;

typedef struct {
    u8 data[0x100];
    u8 actuator[6];     /* 0x100 */
    u8 align[6];        /* 0x106 */
    u8 pad_10c[4];
} PadSlot;

typedef struct { PadSlot slot[4]; } PadPort;

#define PAD(port_, slot_) (&((PadPort *)(void *)av1_g_004458c0)[port_].slot[slot_])

enum { STEP_ANALOG = 40, STEP_MOTORS = 70, STEP_PRESSURE = 76, STEP_DONE = 99 };

/* Runs one step of a controller's setup. Returns 1 when the setup is finished and the controller can be read. */
s32 func_002DAAE8(Pad *self) {
    s32 ready;
    s32 state = av1_fn_0036d3e0(self->port, self->slot);

    if (state == 0 || state == 7) {
        av1_fn_002daac8(self, 1);
        return 0;
    }
    switch (self->step) {
    case 0: {
        s32 id, extended;

        self->status = -2;
        if (state != 6 && state != 2) {
            break;
        }
        id = av1_fn_0036d648(self->port, self->slot, 1, 0);
        if (id == 0) {
            break;
        }
        extended = av1_fn_0036d648(self->port, self->slot, 2, 0);
        if (extended > 0) {
            id = extended;
        }
        switch (id) {
        case 4: self->step = STEP_ANALOG; break;
        case 7: self->step = STEP_MOTORS; break;
        default: self->step = STEP_DONE; break;
        }
        break;
    }
    case STEP_ANALOG:
        if (av1_fn_0036d648(self->port, self->slot, 2, 0) == 0) {
            self->status = 4;
            self->step = STEP_DONE;
            break;
        }
        self->step++;
        /* fall through */
    case STEP_ANALOG + 1:
        if (av1_fn_0036d780(self->port, self->slot, 1, 3) == 1) {
            self->step++;
        }
        break;
    case STEP_ANALOG + 2:
        if (av1_fn_0036d4c8(self->port, self->slot) == 1) {
            self->step--;
        }
        if (av1_fn_0036d4c8(self->port, self->slot) == 0) {
            self->step = 0;
        }
        break;
    case STEP_MOTORS:
        if (av1_fn_0036d520(self->port, self->slot, -1, 0) == 0) {
            self->step = STEP_DONE;
            break;
        }
        if (av1_fn_0036d8f8(self->port, self->slot, PAD(self->port, self->slot)->align) != 0) {
            self->step++;
            av1_fn_0036d4c8(self->port, self->slot);
        }
        break;
    case STEP_MOTORS + 1:
        if (av1_fn_0036d4c8(self->port, self->slot) == 1) {
            self->step--;
        }
        if (av1_fn_0036d4c8(self->port, self->slot) == 0) {
            self->has_actuators = 1;
            self->step++;
        }
        break;
    case STEP_MOTORS + 2:
        if (av1_fn_0036db38(self->port, self->slot) == 1) {
            self->step = STEP_PRESSURE;
        } else {
            self->status = 7;
            self->step = STEP_DONE;
        }
        break;
    case STEP_PRESSURE:
        if (av1_fn_0036db98(self->port, self->slot) == 1) {
            self->step++;
        }
        break;
    case STEP_PRESSURE + 1:
        if (av1_fn_0036d4c8(self->port, self->slot) == 1) {
            self->step--;
        }
        if (av1_fn_0036d4c8(self->port, self->slot) == 0) {
            self->step = STEP_DONE;
            self->status = 0x99;
        }
        break;
    }
    ready = 0;
    if (self->step == STEP_DONE && (state == 6 || state == 2)) {
        ready = 1;
    }
    return ready;
}
