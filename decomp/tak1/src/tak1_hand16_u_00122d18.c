#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* One-byte boolean, returned by value. */
typedef struct { u8 v; } Bool;

typedef struct { u8 used; u8 down; } Button;
typedef struct { Button button[20]; } Pad;
typedef struct {
    s32 pad;          /* 0x00: Pad, or 0 when none is connected */
    u8 pad04[0x30];
    s32 code[27];     /* 0x34: button of each action */
    u8 inverted[27];  /* 0xa0: by action */
    u8 blocked[21];   /* 0xbb: by button */
} Input;

static __inline__ Bool pad_pressed(const Pad *pad, s32 i) {
    Bool r;
    r.v = 0;
    if (pad->button[i].used == 1) r.v = pad->button[i].down == 0;
    return r;
}

/* Whether an action's button was just pressed; without `always`, its other switch must agree. */
Bool func_00122D18(const Input *self, s32 action, s32 always) {
    const Pad *pad = (const Pad *)PS2_PTR(self->pad);
    Bool r;
    r.v = 0;
    if (pad == 0) return r;
    if (always) return pad_pressed(pad, self->code[action]);
    if (self->inverted[action]) {
        s32 code = self->code[action];
        r.v = pad_pressed(pad, code).v && self->blocked[code];
        return r;
    } else {
        s32 code = self->code[action];
        r.v = pad_pressed(pad, code).v && !self->blocked[code];
        return r;
    }
}
