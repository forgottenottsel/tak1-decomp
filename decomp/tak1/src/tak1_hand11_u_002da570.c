#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00444500[];       /* the controller's last report, 32 bytes */
extern const u8 av1_g_00412f48[]; /* message: analog controller without setup */
extern const u8 av1_g_00412f78[]; /* message: controller type changed */
extern void av1_fn_002174f0(const void *, ...);
extern void av1_fn_002d69a0(void *);
extern void av1_fn_002d69d0(void *);
extern void av1_fn_002da998(void *);
extern void av1_fn_002da9e0(void *, s32, s32);
extern void av1_fn_002daac8(void *, s32);
extern s32 av1_fn_002daae8(void *);
extern s32 av1_fn_0036d360(s32, s32, void *);

typedef struct {
    f32 value[17][256];    /* for each input, its value at each reading */
} CurveTable;

typedef struct {
    u8 pad_0000[0x28];
    f32 input[17];          /* 0x0028 */
    u8 pad_006c[8];
    CurveTable curves;      /* 0x0074 */
    s32 port;               /* 0x4474 */
    s32 slot;               /* 0x4478 */
    u8 pad_447c[8];
    s32 status;             /* 0x4484 */
    s32 type;               /* 0x4488 */
    s32 previous_type;      /* 0x448c */
} Pad;

enum { TYPE_WHEEL = 2, TYPE_JOYSTICK = 5, TYPE_ANALOG = 7, TYPE_PRESSURE = 0x99 };

#define PRESSURE(n) ((f32)report[n] * (1.0f / 255.0f))

static __inline__ f32 curve_at(const CurveTable *curves, s32 input, s32 reading) {
    return curves->value[input][reading];
}

/* Reads a controller and turns its report into input values. */
void func_002DA570(Pad *self) {
    u8 *report;

    if (!av1_fn_002daae8(self)) {
        av1_fn_002da998(self);
        return;
    }
    av1_fn_0036d360(self->port, self->slot, av1_g_00444500);
    if (av1_g_00444500[0] != 0) {
        return;
    }
    self->previous_type = self->type;
    self->type = av1_g_00444500[1] >> 4;
    if (self->status == 4) {
        if (self->type == TYPE_ANALOG) {
            av1_fn_002174f0(av1_g_00412f48);
            av1_fn_002daac8(self, 0);
            return;
        }
    } else if (self->type == TYPE_ANALOG && self->status == TYPE_PRESSURE) {
        self->type = TYPE_PRESSURE;
    }
    if (self->previous_type >= 0 && self->previous_type != self->type) {
        av1_fn_002174f0(av1_g_00412f78);
        av1_fn_002daac8(self, 0);
        return;
    }
    av1_fn_002d69a0(self);
    report = av1_g_00444500;
    av1_fn_002da9e0(self, report[2], report[3]);
    switch (self->type) {
    case TYPE_ANALOG:
        self->input[1] = curve_at(&self->curves, 1, report[6]);
        self->input[2] = curve_at(&self->curves, 2, 255 - report[7]);
        self->input[3] = curve_at(&self->curves, 3, report[4]);
        self->input[4] = curve_at(&self->curves, 4, 255 - report[5]);
        break;
    case TYPE_PRESSURE:
        self->input[1] = curve_at(&self->curves, 1, report[6]);
        self->input[2] = curve_at(&self->curves, 2, 255 - report[7]);
        self->input[3] = curve_at(&self->curves, 3, report[4]);
        self->input[4] = curve_at(&self->curves, 4, 255 - report[5]);
        self->input[6] = PRESSURE(8);
        self->input[5] = PRESSURE(9);
        self->input[7] = PRESSURE(10);
        self->input[8] = PRESSURE(11);
        self->input[9] = PRESSURE(12);
        self->input[10] = PRESSURE(13);
        self->input[11] = PRESSURE(14);
        self->input[12] = PRESSURE(15);
        self->input[13] = PRESSURE(16);
        self->input[14] = PRESSURE(17);
        self->input[15] = PRESSURE(18);
        self->input[16] = PRESSURE(19);
        break;
    case TYPE_JOYSTICK:
        self->input[1] = curve_at(&self->curves, 1, report[6]);
        self->input[2] = curve_at(&self->curves, 2, report[7]);
        self->input[3] = curve_at(&self->curves, 3, report[4]);
        self->input[4] = curve_at(&self->curves, 4, report[5]);
        break;
    case TYPE_WHEEL: /* takes its first input from byte 4 */
        self->input[1] = curve_at(&self->curves, 1, report[4]);
        self->input[2] = curve_at(&self->curves, 2, report[7]);
        self->input[3] = curve_at(&self->curves, 3, report[4]);
        self->input[4] = curve_at(&self->curves, 4, report[5]);
        break;
    }
    av1_fn_002d69d0(self);
}
