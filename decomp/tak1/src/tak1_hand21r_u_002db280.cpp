#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* An entry of a virtual table: what to add to the object's address, and the method. */
typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
} Method;

/* An object with a virtual table; its methods are not known. */
typedef struct {
    s32 unknown0;
    s32 unknown4;
    s32 methods; /* 0x8: Method[] */
} Object;

/* Calls of its methods; each entry says what to add to the object's address. */
#define METHOD(object, entry) (&((const Method *)PS2_PTR((object)->methods))[entry])
#define THIS(object, entry) (PS2_ADDR(object) + METHOD(object, entry)->delta)
#define CALL_METHOD(ret, args, object, entry) PS2_CALLFN(ret, args, METHOD(object, entry)->fn)
#define OBJECT_UNKNOWN_30(self, a) CALL_METHOD(s32, (s32, s32), self, 6)(THIS(self, 6), a)
#define OBJECT_UNKNOWN_A8(self) CALL_METHOD(s32, (s32), self, 21)(THIS(self, 21))

extern "C" s32 av1_s9w14s6_002db280(Object *self, s32 length, s32 a) {
    s32 result;
    if (length != 0) {
        result = OBJECT_UNKNOWN_30(self, a) + ((u32)(length + 2) >> 1);
    } else {
        s32 first = OBJECT_UNKNOWN_30(self, a);
        const Method *method = METHOD(self, 6);
        result = first + PS2_CALLFN(s32, (s32, s32), method->fn)(PS2_ADDR(self) + method->delta, OBJECT_UNKNOWN_A8(self)) + 5;
    }
    return result;
}
