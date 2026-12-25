#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00101bb0(void *a0, s32 a1, void *a2);
extern void av1_fn_00101060(void *a0, f32 a1);
extern s32 av1_gp_00420088;
extern void av1_fn_00100db8(void *a0, f32 a1, s32 a2, s32 a3);
extern void av1_fn_00101988(void *a0, s32 a1);
extern u32 av1_fn_00105130(void *a0);
extern void av1_fn_00101008(void *a0, f32 a1, s32 a2);
extern u32 av1_fn_00105168(void *a0);
extern s32 av1_fn_00101168(void *a0, void *a1, s32 a2);
extern void av1_fn_00100c70(void *a0, void *a1);
extern f32 av1_fn_00101cd0(s32 a0, s32 a1);
extern s32 av1_gp_00420070;
extern s32 av1_gp_0042007c;
extern s32 av1_gp_00420074;
extern s32 av1_gp_00420080;
extern s32 av1_gp_00420078;
extern s32 av1_gp_00420084;
extern void av1_fn_00105100(void *a0, u32 a1, u32 a2);

typedef struct {
    u8 pad0[0x10];
    s32 kind;
    s32 axis;
    u8 pad18[0x40];
    u32 message;
    u8 pad5c[0x4];
    s32 reply;
    u8 pad64[0x8];
    s32 next;
} Trigger;

typedef struct {
    u32 buttons;
    u32 message;
} Response;

typedef struct {
    u8 pad0[0x64];
    s32 current;
} Listener;

#define CURRENT(self) ((Trigger *)PS2_PTR((self)->current))
#define DEAD_ZONE 0.3f

enum { TRIGGER_USE = 0, TRIGGER_AXIS_A = 1, TRIGGER_AXIS_B = 2, TRIGGER_AXIS_C = 3, TRIGGER_USE_ALSO = 4, TRIGGER_ENTER = 5 };

/* Walks the triggers in reach and turns them into the buttons to press and a message to show. */
void func_00101D98(register Listener *self, f32 dt, Response *out, s32 id, Trigger *node, s32 event) {
    f32 tilt;
    u8 may_use;
    u8 may_steer;
    may_use = 1;
    may_steer = 1;
    out->buttons = 0;
    if (self->current != 0 && CURRENT(self)->kind == TRIGGER_USE) {
        if (av1_fn_00101bb0(self, id, CURRENT(self)) != 0) {
            av1_fn_00101060(self, dt);
        } else {
            if (CURRENT(self)->reply != -1) {
                out->buttons = out->buttons | av1_gp_00420088;
                out->message = CURRENT(self)->reply;
                may_use = 0;
            }
            av1_fn_00100db8(self, dt, id, 1);
        }
    } else {
        av1_fn_00101988(self, id);
    }
    if (self->current != 0 && CURRENT(self)->kind == TRIGGER_ENTER) {
        if (av1_fn_00105130(self) == 0) {
            av1_fn_00101008(self, dt, id);
        } else {
            if (av1_fn_00105130(self) == 2) {
                may_steer = 0;
                av1_fn_00101060(self, dt);
            }
            if (av1_fn_00105130(self) == 1 && av1_fn_00101bb0(self, id, CURRENT(self)) == 0 && av1_fn_00105168(self) == 0) {
                av1_fn_00101008(self, dt, id);
            }
        }
    }
    if (av1_fn_00105130(self) == 3) {
        av1_fn_00100db8(self, dt, id, 1);
    }
    while (node != 0) {
        if (event == 6) {
            if ((node->kind == TRIGGER_USE || node->kind == TRIGGER_USE_ALSO) && self->current == 0 && may_use != 0) {
                if (av1_fn_00101168(self, node, id) != 0) {
                    av1_fn_00100c70(self, node);
                    out->buttons = out->buttons | av1_gp_00420088;
                    out->message = node->message;
                }
            } else if (node->kind == TRIGGER_AXIS_A && may_steer != 0) {
                tilt = av1_fn_00101cd0(id, node->axis);
                if (tilt < -DEAD_ZONE) {
                    out->buttons = out->buttons | av1_gp_00420070;
                } else if (DEAD_ZONE < tilt) {
                    out->buttons = out->buttons | av1_gp_0042007c;
                }
            } else if (node->kind == TRIGGER_AXIS_B && may_steer != 0) {
                tilt = av1_fn_00101cd0(id, node->axis);
                if (tilt < -DEAD_ZONE) {
                    out->buttons = out->buttons | av1_gp_00420074;
                } else if (DEAD_ZONE < tilt) {
                    out->buttons = out->buttons | av1_gp_00420080;
                }
            } else if (node->kind == TRIGGER_AXIS_C && may_steer != 0) {
                tilt = av1_fn_00101cd0(id, node->axis);
                if (tilt < -DEAD_ZONE) {
                    out->buttons = out->buttons | av1_gp_00420078;
                } else if (DEAD_ZONE < tilt) {
                    out->buttons = out->buttons | av1_gp_00420084;
                }
            }
        }
        if (node->kind == TRIGGER_ENTER && self->current == 0 && av1_fn_00101168(self, node, id) != 0) {
            av1_fn_00100c70(self, node);
            av1_fn_00105100(self, 1, 0);
        }
        node = (Trigger *)PS2_PTR(node->next);
    }
}
