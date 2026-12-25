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
    u8 pad000[0x7c];
    s32 methods; /* 0x7c: Method[] */
} Object;

static __inline__ s32 object_unknown_30(Object *self) {
    const Method *method = &((const Method *)PS2_PTR(self->methods))[6];
    return PS2_CALLFN(s32, (s32), method->fn)(PS2_ADDR(self) + method->delta);
}
static __inline__ s32 object_unknown_38(Object *self) {
    const Method *method = &((const Method *)PS2_PTR(self->methods))[7];
    return PS2_CALLFN(s32, (s32), method->fn)(PS2_ADDR(self) + method->delta);
}
static __inline__ void object_unknown_48(Object *self, f32 value) {
    const Method *method = &((const Method *)PS2_PTR(self->methods))[9];
    PS2_CALLFN(void, (s32, f32), method->fn)(PS2_ADDR(self) + method->delta, value);
}
static __inline__ void object_unknown_50(Object *self) {
    const Method *method = &((const Method *)PS2_PTR(self->methods))[10];
    PS2_CALLFN(void, (s32), method->fn)(PS2_ADDR(self) + method->delta);
}

/* Calls four of the object's methods. */
extern "C" s32 av1_s9w13s5_00322150(void *object, f32 value) {
    Object *self = (Object *)object;
    object_unknown_50(self);
    object_unknown_48(self, value);
    object_unknown_30(self);
    object_unknown_38(self);
    return 1;
}
