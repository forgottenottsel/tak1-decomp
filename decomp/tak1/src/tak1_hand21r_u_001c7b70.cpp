#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern s32 av1_s9w12s5_fn_0021d158(s32 size); /* new */
extern void *av1_s9w12s5_fn_00343a58(s32 text); /* the text's constructor */
}

/* An entry of a virtual table: what to add to the object's address, and the method. */
typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
} Method;

/* A text on the screen. */
typedef struct {
    u8 pad000[0x1a0];
    s32 methods; /* 0x1a0: Method[] */
} Text;

enum { TEXT_SIZE = 0x200 };

/* Calls of its methods; each entry says what to add to the object's address. */
#define METHOD(object, entry) (&((const Method *)PS2_PTR((object)->methods))[entry])
#define THIS(object, entry) (PS2_ADDR(object) + METHOD(object, entry)->delta)
#define CALL_METHOD(ret, args, object, entry) PS2_CALLFN(ret, args, METHOD(object, entry)->fn)
#define TEXT_PLACE(text, x, y) CALL_METHOD(void, (s32, f32, f32), text, 20)(THIS(text, 20), x, y)
#define TEXT_SCALE(text, x, y) CALL_METHOD(void, (s32, f32, f32), text, 24)(THIS(text, 24), x, y)
#define TEXT_ANCHOR(text, x, y) CALL_METHOD(void, (s32, f32, f32), text, 28)(THIS(text, 28), x, y)
#define TEXT_COLOUR(text, red, green, blue, alpha) CALL_METHOD(void, (s32, s32, s32, s32, s32), text, 33)(THIS(text, 33), red, green, blue, alpha)
#define TEXT_OUTLINE(text, on, alpha, x, y) CALL_METHOD(void, (s32, s32, s32, s32, s32), text, 62)(THIS(text, 62), on, alpha, x, y)
#define TEXT_ALIGN(text, along) CALL_METHOD(void, (s32, f32), text, 123)(THIS(text, 123), along)
#define TEXT_WRAP(text, width) CALL_METHOD(void, (s32, f32), text, 125)(THIS(text, 125), width)

/* Makes a yellow text with an outline at x, y. */
extern "C" void *av1_s9w12s5_001c7b70(f32 x, f32 y) {
    Text *text = (Text *)av1_s9w12s5_fn_00343a58(av1_s9w12s5_fn_0021d158(TEXT_SIZE));
    TEXT_OUTLINE(text, 1, 255, 2, 2);
    TEXT_COLOUR(text, 255, 255, 32, 255);
    TEXT_SCALE(text, 1.0f, 1.0f);
    TEXT_ANCHOR(text, 1.0f, 0.5f);
    TEXT_WRAP(text, 600.0f);
    TEXT_PLACE(text, x, y);
    TEXT_ALIGN(text, 1.0f);
    return text;
}
