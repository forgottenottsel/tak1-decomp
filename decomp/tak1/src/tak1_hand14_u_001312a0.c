#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_00421f38; /* the session */

typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
} Method;

typedef struct {
    u8 pad_0000[0x10];
    Method set_image;
    u8 pad_0018[0x60];
    Method method_78;
    u8 pad_0080[0x30];
    Method set_position;
    u8 pad_00b8[0x30];
    Method move_to;
    u8 pad_00f0[0x10];
    Method set_colour;
    u8 pad_0108[0x58];
    Method set_corners;
    u8 pad_0168[0x28];
    Method set_layer;
    u8 pad_0198[0x8];
    Method method_1a0;
    u8 pad_01a8[0x8];
    Method method_1b0;
    u8 pad_01b8[0x10];
    Method hide;
    u8 pad_01d0[0x30];
    Method width;
    u8 pad_0208[0x1e8];
    Method method_3f0;
    u8 pad_03f8[0x8];
    Method make_choice;
} SpriteVtbl;

typedef struct {
    u8 pad_0000[0x1a0];
    s32 vtbl;
    u8 pad_01a4[0x8];
    s32 word_1ac;
} Sprite;

/* The page that shows what was found so far. */
typedef struct {
    u8 pad_0000[0x1a0];
    s32 vtbl;
    u8 pad_01a4[0x578c];
    Sprite upper_left;
    Sprite lower_left;
    Sprite upper_right;
    Sprite lower_right;
    u8 pad_5ff0[0x402c];
    u8 state;
    u8 pad_a01d[0x7];
    u8 flag_a024;
    u8 choice;
    u8 pad_a026[0x1];
    u8 phase;
} StatusPage;

typedef struct {
    u8 pad_0000[0x1b0];
    s32 texture;
} Fonts;

typedef struct {
    u8 pad_0000[0x38d8];
    s32 fonts;
} Session;

static __inline__ const Fonts *fonts(void) { return (const Fonts *)PS2_PTR(((const Session *)PS2_PTR(av1_g_00421f38))->fonts); }

/* The object a method works on. */
static __inline__ u8 *target(void *object, const Method *method) { return (u8 *)object + method->delta; }

/* Sets up the four arrows beside the pages: the ones that lead somewhere can be chosen, the others are hidden. */
void func_001312A0(StatusPage *self) {
    if (self->state != 2) {
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->upper_left)->vtbl))->method_1a0;
            PS2_CALLFN(void, (void *), method->fn)(target(&self->upper_left, method));
        }
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->lower_left)->vtbl))->method_1a0;
            PS2_CALLFN(void, (void *), method->fn)(target(&self->lower_left, method));
        }
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->upper_right)->vtbl))->method_1a0;
            PS2_CALLFN(void, (void *), method->fn)(target(&self->upper_right, method));
        }
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->lower_right)->vtbl))->method_1a0;
            PS2_CALLFN(void, (void *), method->fn)(target(&self->lower_right, method));
        }
        if (self->flag_a024) {
            if (PS2_CALLFN(s32, (void *), ((const SpriteVtbl *)PS2_PTR(self->vtbl))->method_3f0.fn)((u8 *)self + ((const SpriteVtbl *)PS2_PTR(self->vtbl))->method_3f0.delta)) {
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->upper_left)->vtbl))->set_image;
                    PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)(target(&self->upper_left, method), fonts()->texture, 33, 0, 1, 1);
                }
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->upper_left)->vtbl))->set_corners;
                    PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)(target(&self->upper_left, method), 0.0f, 0.0f, 1.0f, 1.0f);
                }
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->upper_right)->vtbl))->set_image;
                    PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)(target(&self->upper_right, method), fonts()->texture, 33, 0, 1, 1);
                }
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->upper_right)->vtbl))->set_corners;
                    PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)(target(&self->upper_right, method), 1.0f, 0.0f, 0.0f, 1.0f);
                }
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->make_choice;
                    PS2_CALLFN(void, (void *, void *), method->fn)(target(self, method), &self->upper_left);
                }
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->make_choice;
                    PS2_CALLFN(void, (void *, void *), method->fn)(target(self, method), &self->upper_right);
                }
            } else {
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->upper_left)->vtbl))->set_image;
                    PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)(target(&self->upper_left, method), fonts()->texture, 42, 0, 1, 1);
                }
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->upper_left)->vtbl))->set_corners;
                    PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)(target(&self->upper_left, method), 1.0f, 0.0f, 0.0f, 1.0f);
                }
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->upper_left)->vtbl))->set_colour;
                    PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)(target(&self->upper_left, method), 1.0f, 1.0f, 1.0f, 0.0f);
                }
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->upper_left)->vtbl))->hide;
                    PS2_CALLFN(void, (void *), method->fn)(target(&self->upper_left, method));
                }
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->upper_right)->vtbl))->set_image;
                    PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)(target(&self->upper_right, method), fonts()->texture, 42, 0, 1, 1);
                }
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->upper_right)->vtbl))->set_corners;
                    PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)(target(&self->upper_right, method), 0.0f, 0.0f, 1.0f, 1.0f);
                }
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->upper_right)->vtbl))->set_colour;
                    PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)(target(&self->upper_right, method), 1.0f, 1.0f, 1.0f, 0.0f);
                }
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->upper_right)->vtbl))->hide;
                    PS2_CALLFN(void, (void *), method->fn)(target(&self->upper_right, method));
                }
            }
            {
                const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->lower_left)->vtbl))->set_image;
                PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)(target(&self->lower_left, method), fonts()->texture, 42, 0, 1, 1);
            }
            {
                const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->lower_left)->vtbl))->set_corners;
                PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)(target(&self->lower_left, method), 1.0f, 0.0f, 0.0f, 1.0f);
            }
            {
                const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->lower_right)->vtbl))->set_image;
                PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)(target(&self->lower_right, method), fonts()->texture, 42, 0, 1, 1);
            }
            {
                const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->lower_right)->vtbl))->set_corners;
                PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)(target(&self->lower_right, method), 0.0f, 0.0f, 1.0f, 1.0f);
            }
            if ((self->state == 0 && self->choice < 2) || (self->state == 1 && self->phase == 0)) {
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->lower_left)->vtbl))->set_colour;
                    PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)(target(&self->lower_left, method), 1.0f, 1.0f, 1.0f, 0.0f);
                }
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->lower_right)->vtbl))->set_colour;
                    PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)(target(&self->lower_right, method), 1.0f, 1.0f, 1.0f, 0.0f);
                }
            } else {
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->lower_left)->vtbl))->set_colour;
                    PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)(target(&self->lower_left, method), 1.0f, 1.0f, 1.0f, 1.0f);
                }
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->lower_right)->vtbl))->set_colour;
                    PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)(target(&self->lower_right, method), 1.0f, 1.0f, 1.0f, 1.0f);
                }
            }
            {
                const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->lower_left)->vtbl))->hide;
                PS2_CALLFN(void, (void *), method->fn)(target(&self->lower_left, method));
            }
            {
                const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->lower_right)->vtbl))->hide;
                PS2_CALLFN(void, (void *), method->fn)(target(&self->lower_right, method));
            }
        } else {
            {
                const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->upper_left)->vtbl))->set_image;
                PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)(target(&self->upper_left, method), fonts()->texture, 42, 0, 1, 1);
            }
            {
                const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->upper_left)->vtbl))->set_corners;
                PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)(target(&self->upper_left, method), 1.0f, 0.0f, 0.0f, 1.0f);
            }
            {
                const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->upper_right)->vtbl))->set_image;
                PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)(target(&self->upper_right, method), fonts()->texture, 42, 0, 1, 1);
            }
            {
                const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->upper_right)->vtbl))->set_corners;
                PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)(target(&self->upper_right, method), 0.0f, 0.0f, 1.0f, 1.0f);
            }
            if (PS2_CALLFN(s32, (void *), ((const SpriteVtbl *)PS2_PTR(self->vtbl))->method_3f0.fn)((u8 *)self + ((const SpriteVtbl *)PS2_PTR(self->vtbl))->method_3f0.delta)) {
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->upper_left)->vtbl))->set_colour;
                    PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)(target(&self->upper_left, method), 1.0f, 1.0f, 1.0f, 1.0f);
                }
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->upper_right)->vtbl))->set_colour;
                    PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)(target(&self->upper_right, method), 1.0f, 1.0f, 1.0f, 1.0f);
                }
            } else {
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->upper_left)->vtbl))->set_colour;
                    PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)(target(&self->upper_left, method), 1.0f, 1.0f, 1.0f, 0.0f);
                }
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->upper_right)->vtbl))->set_colour;
                    PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)(target(&self->upper_right, method), 1.0f, 1.0f, 1.0f, 0.0f);
                }
            }
            if ((self->state == 0 && self->choice < 2) || (self->state == 1 && self->phase == 0)) {
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->lower_left)->vtbl))->set_image;
                    PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)(target(&self->lower_left, method), fonts()->texture, 42, 0, 1, 1);
                }
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->lower_left)->vtbl))->set_corners;
                    PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)(target(&self->lower_left, method), 1.0f, 0.0f, 0.0f, 1.0f);
                }
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->lower_left)->vtbl))->set_colour;
                    PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)(target(&self->lower_left, method), 1.0f, 1.0f, 1.0f, 0.0f);
                }
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->lower_left)->vtbl))->hide;
                    PS2_CALLFN(void, (void *), method->fn)(target(&self->lower_left, method));
                }
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->lower_right)->vtbl))->set_image;
                    PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)(target(&self->lower_right, method), fonts()->texture, 42, 0, 1, 1);
                }
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->lower_right)->vtbl))->set_corners;
                    PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)(target(&self->lower_right, method), 0.0f, 0.0f, 1.0f, 1.0f);
                }
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->lower_right)->vtbl))->set_colour;
                    PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)(target(&self->lower_right, method), 1.0f, 1.0f, 1.0f, 0.0f);
                }
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->lower_right)->vtbl))->hide;
                    PS2_CALLFN(void, (void *), method->fn)(target(&self->lower_right, method));
                }
            } else {
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->lower_left)->vtbl))->set_image;
                    PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)(target(&self->lower_left, method), fonts()->texture, 33, 0, 1, 1);
                }
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->lower_left)->vtbl))->set_corners;
                    PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)(target(&self->lower_left, method), 0.0f, 0.0f, 1.0f, 1.0f);
                }
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->lower_left)->vtbl))->set_colour;
                    PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)(target(&self->lower_left, method), 1.0f, 1.0f, 1.0f, 1.0f);
                }
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->lower_right)->vtbl))->set_image;
                    PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)(target(&self->lower_right, method), fonts()->texture, 33, 0, 1, 1);
                }
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->lower_right)->vtbl))->set_corners;
                    PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)(target(&self->lower_right, method), 1.0f, 0.0f, 0.0f, 1.0f);
                }
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->lower_right)->vtbl))->set_colour;
                    PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)(target(&self->lower_right, method), 1.0f, 1.0f, 1.0f, 1.0f);
                }
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->make_choice;
                    PS2_CALLFN(void, (void *, void *), method->fn)(target(self, method), &self->lower_left);
                }
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->make_choice;
                    PS2_CALLFN(void, (void *, void *), method->fn)(target(self, method), &self->lower_right);
                }
            }
            {
                const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->upper_left)->vtbl))->hide;
                PS2_CALLFN(void, (void *), method->fn)(target(&self->upper_left, method));
            }
            {
                const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->upper_right)->vtbl))->hide;
                PS2_CALLFN(void, (void *), method->fn)(target(&self->upper_right, method));
            }
        }
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->upper_left)->vtbl))->set_position;
            PS2_CALLFN(void, (void *, f32, f32), method->fn)(target(&self->upper_left, method), 0.2f, 0.248f);
        }
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->upper_left)->vtbl))->move_to;
            PS2_CALLFN(void, (void *, f32, f32), method->fn)(target(&self->upper_left, method), PS2_CALLFN(f32, (void *), ((const SpriteVtbl *)PS2_PTR((&self->upper_left)->vtbl))->width.fn)(target(&self->upper_left, &((const SpriteVtbl *)PS2_PTR((&self->upper_left)->vtbl))->width)) * -0.5f, 0.0f);
        }
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->upper_left)->vtbl))->method_78;
            PS2_CALLFN(void, (void *), method->fn)(target(&self->upper_left, method));
        }
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->upper_left)->vtbl))->set_layer;
            PS2_CALLFN(void, (void *, s32), method->fn)(target(&self->upper_left, method), 0x6000);
        }
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->upper_right)->vtbl))->set_position;
            PS2_CALLFN(void, (void *, f32, f32), method->fn)(target(&self->upper_right, method), 0.8f, 0.248f);
        }
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->upper_right)->vtbl))->move_to;
            PS2_CALLFN(void, (void *, f32, f32), method->fn)(target(&self->upper_right, method), PS2_CALLFN(f32, (void *), ((const SpriteVtbl *)PS2_PTR((&self->upper_right)->vtbl))->width.fn)(target(&self->upper_right, &((const SpriteVtbl *)PS2_PTR((&self->upper_right)->vtbl))->width)) * -0.5f, 0.0f);
        }
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->upper_right)->vtbl))->method_78;
            PS2_CALLFN(void, (void *), method->fn)(target(&self->upper_right, method));
        }
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->upper_right)->vtbl))->set_layer;
            PS2_CALLFN(void, (void *, s32), method->fn)(target(&self->upper_right, method), 0x6000);
        }
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->lower_left)->vtbl))->set_position;
            PS2_CALLFN(void, (void *, f32, f32), method->fn)(target(&self->lower_left, method), 0.14f, 0.398f);
        }
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->lower_left)->vtbl))->move_to;
            PS2_CALLFN(void, (void *, f32, f32), method->fn)(target(&self->lower_left, method), PS2_CALLFN(f32, (void *), ((const SpriteVtbl *)PS2_PTR((&self->upper_left)->vtbl))->width.fn)(target(&self->upper_left, &((const SpriteVtbl *)PS2_PTR((&self->upper_left)->vtbl))->width)) * -0.5f, -10.0f);
        }
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->lower_left)->vtbl))->method_78;
            PS2_CALLFN(void, (void *), method->fn)(target(&self->lower_left, method));
        }
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->lower_left)->vtbl))->set_layer;
            PS2_CALLFN(void, (void *, s32), method->fn)(target(&self->lower_left, method), 0x6000);
        }
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->lower_right)->vtbl))->set_position;
            PS2_CALLFN(void, (void *, f32, f32), method->fn)(target(&self->lower_right, method), 0.86f, 0.398f);
        }
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->lower_right)->vtbl))->move_to;
            PS2_CALLFN(void, (void *, f32, f32), method->fn)(target(&self->lower_right, method), PS2_CALLFN(f32, (void *), ((const SpriteVtbl *)PS2_PTR((&self->upper_right)->vtbl))->width.fn)(target(&self->upper_right, &((const SpriteVtbl *)PS2_PTR((&self->upper_right)->vtbl))->width)) * -0.5f, -10.0f);
        }
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->lower_right)->vtbl))->method_78;
            PS2_CALLFN(void, (void *), method->fn)(target(&self->lower_right, method));
        }
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->lower_right)->vtbl))->set_layer;
            PS2_CALLFN(void, (void *, s32), method->fn)(target(&self->lower_right, method), 0x6000);
        }
    } else {
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->upper_left)->vtbl))->method_1b0;
            PS2_CALLFN(void, (void *), method->fn)(target(&self->upper_left, method));
        }
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->lower_left)->vtbl))->method_1b0;
            PS2_CALLFN(void, (void *), method->fn)(target(&self->lower_left, method));
        }
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->upper_right)->vtbl))->method_1b0;
            PS2_CALLFN(void, (void *), method->fn)(target(&self->upper_right, method));
        }
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->lower_right)->vtbl))->method_1b0;
            PS2_CALLFN(void, (void *), method->fn)(target(&self->lower_right, method));
        }
    }
}
