#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002dc720(void *self);
extern s32 av1_fn_00285138(void *ref, s32 node, s32 pose, s32 flags);
extern void av1_fn_002ae3e8(s32 node, s32 a, s32 b);
extern void av1_fn_00297af0(s32 node, s32 pose);
extern s32 av1_fn_0021d158(s32 size);
extern s32 av1_fn_002974b0(s32 list, s32 capacity, s32 node);
extern s32 av1_fn_00297620(s32 list, s32 data, void *owner);

/* Reference to a model: either packed data in memory or a resource id. */
typedef struct {
    s32 data;
    s32 id;
} ModelRef;

typedef struct {
    u8 pad00[0xa4];
    s32 node;       /* 0xa4 */
    u8 pada8[0x18];
    s32 attachments; /* 0xc0 */
    u8 padc4[0xb0];
    s32 frame;      /* 0x174 */
} Model;

#define S32AT(p, off) (*(s32 *)PS2_PTR((p) + (off)))
#define NODE_POSE 0xb0
#define DATA_IS_ATTACHMENT 0x11

/* Loads the model that ref points to; packed attachment data goes into a list of its own. Returns 1 on success. */
s32 func_002DC598(Model *self, ModelRef *ref) {
    ModelRef base;
    s32 attachments;
    s32 loaded;
    s32 data;

    if (ref == 0) {
        return 0;
    }
    av1_fn_002dc720(self);
    attachments = 0;
    base = *ref;
    while (base.data != 0 && *(u8 *)PS2_PTR(base.data) == DATA_IS_ATTACHMENT) {
        base.data = 0;
        attachments++;
    }
    loaded = 0;
    if (base.data != 0 || base.id != 0) {
        if (av1_fn_00285138(&base, self->node, self->node + NODE_POSE, 0) == 0) {
            return 0;
        }
        loaded = 1;
        S32AT(self->node, 0xc8) = PS2_ADDR(self);
        av1_fn_002ae3e8(self->node, 0, 0);
    }
    if (!loaded) {
        if (attachments == 0) {
            return 0;
        }
        av1_fn_00297af0(self->node, self->node + NODE_POSE);
        S32AT(self->node, 0xc8) = PS2_ADDR(self);
    }
    if (attachments > 0) {
        self->attachments = av1_fn_002974b0(av1_fn_0021d158(0x14), attachments, self->node);
        data = ref->data;
        while (data != 0 && *(u8 *)PS2_PTR(data) == DATA_IS_ATTACHMENT) {
            if (av1_fn_00297620(self->attachments, data, self) == 0) {
                return 0;
            }
            data = 0;
        }
        S32AT(self->node, 0x78) = S32AT(S32AT(self->attachments, 0xc), 0x78);
    }
    *(ModelRef *)PS2_PTR(self->node + 0x1a8) = *ref;
    S32AT(self->node, 0x1c0) = S32AT(self->node, 0x7c);
    self->frame = 0;
    return 1;
}
