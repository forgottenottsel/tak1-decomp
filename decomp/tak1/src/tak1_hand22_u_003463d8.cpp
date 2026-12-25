#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* An entry of a virtual table: what to add to the object's address, and the method. */
struct Method {
    s16 delta;
    s16 index;
    s32 fn;
};

/* A picture on the screen. */
struct Sprite {
    u8 pad_000[0x14];
    s32 picture;
    s32 frame;
    u8 pad_01c[0x184];
    s32 methods; /* 0x1a0: Method[] */
};

struct Box : Sprite { u8 pad_1a4[0xc]; };
struct Side { Box corner; Box pieces[5]; };
struct Frame : Box { Box back; Side top, right, left, bottom; Box shine; };

extern "C" {
extern u8 av1_g_0042b908[];
extern void av1_fn_0033f990(void *self);
extern void av1_fn_00340028(void *sprite, s32 picture, s32 frame, s32 a3, s32 a4, s32 a5);
extern void av1_fn_00340318(void *sprite, f32 x, f32 y);
extern void av1_fn_00340328(void *sprite);
extern void av1_fn_00340348(void *sprite, f32 width, f32 height);
extern void av1_fn_003403e8(void *sprite, f32 degrees);
extern void av1_fn_003403f0(void *sprite, s32 layer);
extern f32 av1_fn_00341120(const void *sprite);
extern f32 av1_fn_00341128(const void *sprite);
}

#define PLAIN_FRAME 0x12345678

/* The address a method of the object gets. For a method that returns a value the game's compiler works it out as a
 * value of its own, so those calls go through this function. */
static __inline__ s32 this_for(const Sprite *sprite, s32 delta) { return PS2_ADDR(sprite) + delta; }
/* Calls of its methods; each entry says what to add to the object's address. */
#define METHOD(object, entry) (&((const Method *)PS2_PTR((object)->methods))[entry])
#define SPRITE_SET_PICTURE(sprite, picture, frame) __extension__ ({ const Method *method_ = METHOD(sprite, 12); PS2_CALLFN(void, (s32, s32, s32, s32, s32, s32), method_->fn)(PS2_ADDR(sprite) + method_->delta, picture, frame, 0, 1, 1); })
#define SPRITE_START(sprite) __extension__ ({ const Method *method_ = METHOD(sprite, 15); PS2_CALLFN(void, (s32), method_->fn)(PS2_ADDR(sprite) + method_->delta); })
#define SPRITE_SET_SIZE(sprite, width, height) __extension__ ({ const Method *method_ = METHOD(sprite, 16); PS2_CALLFN(void, (s32, f32, f32), method_->fn)(PS2_ADDR(sprite) + method_->delta, width, height); })
#define SPRITE_SET_SCALE(sprite, x, y) __extension__ ({ const Method *method_ = METHOD(sprite, 24); PS2_CALLFN(void, (s32, f32, f32), method_->fn)(PS2_ADDR(sprite) + method_->delta, x, y); })
#define SPRITE_SET_ROTATION(sprite, degrees) __extension__ ({ const Method *method_ = METHOD(sprite, 26); PS2_CALLFN(void, (s32, f32), method_->fn)(PS2_ADDR(sprite) + method_->delta, degrees); })
#define SPRITE_SET_LAYER(sprite, layer) __extension__ ({ const Method *method_ = METHOD(sprite, 50); PS2_CALLFN(void, (s32, s32), method_->fn)(PS2_ADDR(sprite) + method_->delta, layer); })
#define SPRITE_WIDTH(sprite) __extension__ ({ const Method *method_ = METHOD(sprite, 64); PS2_CALLFN(f32, (s32), method_->fn)(this_for(sprite, method_->delta)); })
#define SPRITE_HEIGHT(sprite) __extension__ ({ const Method *method_ = METHOD(sprite, 65); PS2_CALLFN(f32, (s32), method_->fn)(this_for(sprite, method_->delta)); })
#define SPRITE_SET_TEXT(sprite, text, x, y) __extension__ ({ const Method *method_ = METHOD(sprite, 102); PS2_CALLFN(void, (s32, const void *, f32, f32), method_->fn)(PS2_ADDR(sprite) + method_->delta, text, x, y); })

/* Gives a window its pictures: a plain one uses one picture for everything, others turn and mirror the pictures of the frame. */
extern "C" void func_003463D8(Frame *self) {
    f32 width, height;
    av1_fn_0033f990(self);
    if (self->frame == PLAIN_FRAME) {
        av1_fn_00340028(&self->back, self->picture, self->frame, 0, 1, 1);
        av1_fn_00340028(&self->shine, self->picture, self->frame, 0, 1, 1);
        av1_fn_00340028(&self->top.corner, self->picture, self->frame, 0, 1, 1);
        av1_fn_00340028(&self->right.corner, self->picture, self->frame, 0, 1, 1);
        av1_fn_00340028(&self->left.corner, self->picture, self->frame, 0, 1, 1);
        av1_fn_00340028(&self->bottom.corner, self->picture, self->frame, 0, 1, 1);
        av1_fn_00340348(&self->top.corner, 4.0f, 4.0f);
        av1_fn_00340348(&self->right.corner, 4.0f, 0.0f);
        av1_fn_00340348(&self->left.corner, 4.0f, 4.0f);
        av1_fn_00340348(&self->bottom.corner, 4.0f, 4.0f);
        for (s32 i = 0; i < 5; i++) {
            SPRITE_SET_PICTURE(&self->top.pieces[i], self->picture, self->frame);
            SPRITE_SET_PICTURE(&self->right.pieces[i], self->picture, self->frame);
            SPRITE_SET_PICTURE(&self->left.pieces[i], self->picture, self->frame);
            SPRITE_SET_PICTURE(&self->bottom.pieces[i], self->picture, self->frame);
            SPRITE_SET_SIZE(&self->top.pieces[i], 4.0f, 4.0f);
            SPRITE_SET_SIZE(&self->right.pieces[i], 4.0f, 0.0f);
            SPRITE_SET_SIZE(&self->left.pieces[i], 4.0f, 4.0f);
            SPRITE_SET_SIZE(&self->bottom.pieces[i], 4.0f, 4.0f);
        }
    } else {
        av1_fn_00340028(&self->back, self->picture, self->frame, 0, 1, 1);
        av1_fn_00340028(&self->shine, self->picture, self->frame, 0, 1, 1);
        av1_fn_00340028(&self->right.corner, self->picture, self->frame + 1, 0, 1, 1);
        av1_fn_00340028(&self->left.corner, self->picture, self->frame + 1, 0, 1, 1);
        av1_fn_003403e8(&self->left.corner, 90.0f);
        av1_fn_00340028(&self->top.corner, self->picture, self->frame + 1, 0, 1, 1);
        av1_fn_00340318(&self->top.corner, -1.0f, 1.0f);
        av1_fn_00340028(&self->bottom.corner, self->picture, self->frame + 1, 0, 1, 1);
        av1_fn_00340318(&self->bottom.corner, -1.0f, 1.0f);
        av1_fn_003403e8(&self->bottom.corner, -90.0f);
        for (s32 i = 0; i < 5; i++) {
            SPRITE_SET_PICTURE(&self->top.pieces[i], self->picture, self->frame + 2);
            SPRITE_SET_PICTURE(&self->right.pieces[i], self->picture, self->frame + 2);
            SPRITE_SET_ROTATION(&self->right.pieces[i], 90.0f);
            SPRITE_SET_SCALE(&self->right.pieces[i], 1.0f, -1.0f);
            SPRITE_SET_PICTURE(&self->bottom.pieces[i], self->picture, self->frame + 2);
            SPRITE_SET_ROTATION(&self->bottom.pieces[i], 90.0f);
            SPRITE_SET_SCALE(&self->bottom.pieces[i], 1.0f, -1.0f);
            SPRITE_SET_PICTURE(&self->left.pieces[i], self->picture, self->frame + 2);
        }
        av1_fn_00340328(&self->top.corner);
        av1_fn_00340328(&self->right.corner);
        av1_fn_00340328(&self->left.corner);
        av1_fn_00340328(&self->bottom.corner);
        for (s32 i = 0; i < 5; i++) {
            SPRITE_START(&self->top.pieces[i]);
            SPRITE_START(&self->right.pieces[i]);
            SPRITE_START(&self->left.pieces[i]);
            SPRITE_START(&self->bottom.pieces[i]);
        }
    }
    SPRITE_SET_TEXT(self, av1_g_0042b908, 0.5f, 0.0f);
    av1_fn_003403f0(&self->back, -50);
    av1_fn_003403f0(&self->top.corner, -50);
    av1_fn_003403f0(&self->right.corner, -50);
    av1_fn_003403f0(&self->left.corner, -50);
    av1_fn_003403f0(&self->bottom.corner, -50);
    for (s32 i = 0; i < 5; i++) {
        SPRITE_SET_LAYER(&self->top.pieces[i], -52);
        SPRITE_SET_LAYER(&self->right.pieces[i], -52);
        SPRITE_SET_LAYER(&self->left.pieces[i], -52);
        SPRITE_SET_LAYER(&self->bottom.pieces[i], -52);
    }
    av1_fn_003403f0(&self->shine, -51);
    width = 0.0f;
    width += av1_fn_00341120(&self->top.corner);
    width += SPRITE_WIDTH(&self->top.pieces[0]);
    width += av1_fn_00341120(&self->right.corner);
    height = 0.0f;
    height += av1_fn_00341128(&self->top.corner);
    height += SPRITE_HEIGHT(&self->bottom.pieces[0]);
    height += av1_fn_00341128(&self->bottom.corner);
    SPRITE_SET_SIZE(self, width, height);
}
