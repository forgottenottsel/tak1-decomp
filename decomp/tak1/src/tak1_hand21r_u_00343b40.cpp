#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern void av1_s9w12s3_fn_0033f990(void *text);
extern s32 av1_s9w12s3_fn_00335168(void);
}

/* An entry of a virtual table: what to add to the object's address, and the method. */
typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
} Method;

/* A text on the screen. Methods named by offset are not known. */
typedef struct {
    u8 pad000[0x1a0];
    s32 methods; /* 0x1a0: Method[] */
    u8 pad1a4[0x3c];
    s32 unknown1e0;
} Text;

/* Calls of its methods; each entry says what to add to the object's address. */
#define METHOD(object, entry) (&((const Method *)PS2_PTR((object)->methods))[entry])
#define THIS(object, entry) (PS2_ADDR(object) + METHOD(object, entry)->delta)
#define CALL_METHOD(ret, args, object, entry) PS2_CALLFN(ret, args, METHOD(object, entry)->fn)
#define TEXT_UNKNOWN_1E8(text, value) CALL_METHOD(void, (s32, s32), text, 61)(THIS(text, 61), value)
#define TEXT_UNKNOWN_330(text) CALL_METHOD(void, (s32), text, 102)(THIS(text, 102))
#define TEXT_UNKNOWN_358(text) CALL_METHOD(void, (s32), text, 107)(THIS(text, 107))
#define TEXT_UNKNOWN_3A8(text, value) CALL_METHOD(void, (s32, f32), text, 117)(THIS(text, 117), value)
#define TEXT_UNKNOWN_3B8(text, value) CALL_METHOD(void, (s32, f32), text, 119)(THIS(text, 119), value)
#define TEXT_UNKNOWN_3C8(text, value) CALL_METHOD(void, (s32, f32), text, 121)(THIS(text, 121), value)
#define TEXT_ALIGN(text, along) CALL_METHOD(void, (s32, f32), text, 123)(THIS(text, 123), along)
#define TEXT_WRAP(text, width) CALL_METHOD(void, (s32, f32), text, 125)(THIS(text, 125), width)
#define TEXT_UNKNOWN_3F8(text, a, b) CALL_METHOD(void, (s32, f32, f32), text, 127)(THIS(text, 127), a, b)
#define TEXT_UNKNOWN_418(text, value) CALL_METHOD(void, (s32, f32), text, 131)(THIS(text, 131), value)

/* Gives a text its first values. */
extern "C" void av1_s9w12s3_00343b40(void *object) {
    Text *text = (Text *)object;
    const Method *set_font;
    av1_s9w12s3_fn_0033f990(text);
    TEXT_UNKNOWN_330(text);
    set_font = METHOD(text, 100);
    PS2_CALLFN(void, (s32, s32, f32, f32), set_font->fn)(PS2_ADDR(text) + set_font->delta, av1_s9w12s3_fn_00335168(), 0.0f, 0.0f);
    TEXT_UNKNOWN_1E8(text, 0x80);
    TEXT_UNKNOWN_3A8(text, 0.0f);
    TEXT_UNKNOWN_3B8(text, 0.0f);
    TEXT_UNKNOWN_418(text, 0.0f);
    TEXT_UNKNOWN_3C8(text, 0.0f);
    TEXT_ALIGN(text, 0.0f);
    TEXT_WRAP(text, 0.0f);
    TEXT_UNKNOWN_3F8(text, 0.0f, 0.0f);
    text->unknown1e0 = 1;
    TEXT_UNKNOWN_358(text);
}
