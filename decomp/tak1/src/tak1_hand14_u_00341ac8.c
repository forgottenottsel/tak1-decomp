#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* A virtual function, as the game's compiler stores it. */
typedef struct { s16 this_offset; s16 index; s32 function; } Method;

/* One picture of an animation. */
typedef struct {
    u8 pad00[8];
    u16 texture;        /* 0x08 */
    u8 pad0a[4];
    u16 following;      /* 0x0e: pictures that follow this one */
} Picture;

typedef struct { u8 pad00[0x30]; s32 pictures; } PictureSet;

typedef struct {
    u8 pad000[0x10];
    s32 set;            /* 0x010: PictureSet * */
    s32 bank;           /* 0x014 */
    s32 picture;        /* 0x018: index in the set, or a texture of its own */
    u8 pad01c[0x158];
    s32 images;         /* 0x174: s32 * */
    s32 image_count;    /* 0x178 */
    u8 pad17c[8];
    s32 loaded_set;     /* 0x184: what the images were made from */
    s32 loaded_bank;
    s32 loaded_picture;
    u8 pad190[0x10];
    s32 methods;        /* 0x1a0 */
} Widget;

enum { NOT_IN_SET = 0x12345678, SET_IMAGE_COUNT = 89 };

extern void av1_fn_002b2448(s32 bank);
extern s32 av1_fn_002b2640(s32 texture, s32 a, s32 b, s32 c, void *corners, void *colours, void *options, u32 mask);
extern void av1_fn_002b2c20(s32 image, s32 a);
extern void av1_fn_002b2da0(s32 image);
extern void av1_fn_00342b90(void *self);
extern u8 av1_g_004461b0[];
extern u8 av1_g_004461f0[];
extern u8 av1_gp_0042cf38[8];
/* Set once the static arrays av1_g_004461b0 and av1_g_004461f0 have been started up. */
extern s32 av1_gp_0042cf30;
extern s32 av1_gp_0042cf34;

#define IMAGES(self) ((s32 *)PS2_PTR((self)->images))
#define PICTURES(self) ((const Picture *)PS2_PTR(((const PictureSet *)PS2_PTR((self)->set))->pictures))

/* The start-up of a static array of four elements that need nothing done. */
static __inline__ void construct_four(void) {
    s32 i;
    for (i = 3; i != -1; i--) { }
}
static __inline__ void set_image_count(Widget *self, s32 count) {
    const Method *method = &((const Method *)PS2_PTR(self->methods))[SET_IMAGE_COUNT];
    PS2_CALLFN(s32, (void *, s32), method->function)((u8 *)self + method->this_offset, count);
}
static __inline__ void free_image(Widget *self, s32 i) {
    if (IMAGES(self)[i] != 0) av1_fn_002b2da0(IMAGES(self)[i]);
}
static __inline__ s32 make_image(s32 texture) {
    return av1_fn_002b2640(texture, 0, 0, 0, av1_g_004461b0, av1_g_004461f0, av1_gp_0042cf38, 0xffffffffU);
}
static __inline__ void start_image(Widget *self, s32 i) {
    if (IMAGES(self)[i] != 0) av1_fn_002b2c20(IMAGES(self)[i], 0);
}

/* Makes the images of the widget's picture and the ones that follow it, unless they are the ones it already has. */
void func_00341AC8(Widget *self) {
    s32 i;

    if (self->images != 0 && IMAGES(self)[0] != 0 && self->loaded_bank == self->bank && self->loaded_picture == self->picture) return;
    if (!av1_gp_0042cf30) {
        construct_four();
        av1_gp_0042cf30 = 1;
    }
    if (!av1_gp_0042cf34) {
        construct_four();
        av1_gp_0042cf34 = 1;
    }
    if (self->bank != 0) {
        av1_fn_002b2448(self->bank);
        if (self->set != 0) {
            if (PICTURES(self) == 0 || self->picture == NOT_IN_SET) {
                set_image_count(self, 1);
                free_image(self, 0);
                IMAGES(self)[0] = make_image(self->picture);
                start_image(self, 0);
            } else {
                set_image_count(self, PICTURES(self)[self->picture].following + 1);
                for (i = 0; i < self->image_count; i++) {
                    free_image(self, i);
                    IMAGES(self)[i] = make_image(PICTURES(self)[self->picture + i].texture);
                    start_image(self, i);
                }
            }
            self->loaded_set = self->set;
            self->loaded_bank = self->bank;
            self->loaded_picture = self->picture;
        }
    }
    av1_fn_00342b90(self);
}
