#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* A virtual function, as the game's compiler stores it. */
typedef struct { s16 this_offset; s16 pad; s32 function; } Method;
typedef struct { Method pad[2]; Method begin, next, end; } Methods;

typedef struct { f32 x, y; } Scale;
typedef struct {
    Scale scales[0x100];
    s32 methods;        /* 0x800 */
} Scaler;


#define METHODS(self) ((const Methods *)PS2_PTR((self)->methods))
#define THIS(self, method) ((u8 *)(self) + (method).this_offset)

static __inline__ f32 magnitude(f32 v) { f32 r; PS2_FPU_ABS_S(r, v); return r; }
static __inline__ bool is_zero(f32 v) { return magnitude(v) < 1e-7f; }
static __inline__ bool is_nonzero(f32 v) { return !is_zero(v); }
static __inline__ bool begin(Scaler *self, s32 first, s32 second) {
    return PS2_CALLFN(bool, (void *, s32, s32), METHODS(self)->begin.function)(THIS(self, METHODS(self)->begin), first, second);
}

static __inline__ bool cannot_begin(Scaler *self, s32 first, s32 second) { return !begin(self, first, second); }

/* Multiplies together the scales that lead to an entry; false if the horizontal one comes out as nothing. */
extern "C" bool func_003485F0(Scaler *self, s32 first, s32 second, f32 *x, f32 *y) {
    bool valid;
    ps2_u128 value;
    u8 index;

    *x = 1.0f;
    *y = 1.0f;
    if (cannot_begin(self, first, second)) return true;
    valid = true;
    while (valid && PS2_CALLFN(s32, (void *, void *, u8 *), METHODS(self)->next.function)(THIS(self, METHODS(self)->next), &value, &index)) {
        const Scale *scale = &self->scales[index];
        *x *= scale->x;
        *y *= scale->y;
        valid = is_nonzero(*x);
    }
    PS2_CALLFN(void, (void *), METHODS(self)->end.function)(THIS(self, METHODS(self)->end));
    return valid;
}
