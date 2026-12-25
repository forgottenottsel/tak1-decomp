#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 m[9]; } Rotation;

/* An entry of a C++ virtual table. */
typedef struct { s16 this_offset; s16 pad; s32 function; } Virtual;

typedef struct {
    u8 pad00[0x90];
    Virtual moved;      /* 0x90 */
    u8 pad98[0x10];
    Virtual update;     /* 0xa8 */
} Table;

typedef struct {
    u8 pad00[0x30];
    s32 table;          /* 0x30 */
    u8 pad34[0xc];
    ps2_u128 position;  /* 0x40 */
    Rotation rotation;  /* 0x50 */
    u8 pad74[0xc];
    ps2_u128 velocity;  /* 0x80 */
    ps2_u128 spin;      /* 0x90 */
} Body;

#define TABLE(self) ((const Table *)PS2_PTR((self)->table))
#define CALL(self, entry) \
    PS2_CALLFN(void, (void *), (entry).function)((u8 *)(self) + (entry).this_offset)

static __inline__ void set_diagonal(Rotation *to, f32 size) {
    to->m[0] = size;
    to->m[1] = 0.0f;
    to->m[2] = 0.0f;
    to->m[3] = 0.0f;
    to->m[4] = size;
    to->m[5] = 0.0f;
    to->m[6] = 0.0f;
    to->m[7] = 0.0f;
    to->m[8] = size;
}
static __inline__ ps2_u128 zero(void) { ps2_u128 v; PS2_MMI_ZERO_NV(v); return v; }

/* Puts the body at the origin, not turned and at rest. */
void func_002DC908(Body *self) {
    ps2_u128 origin = zero();

    self->position = origin;
    set_diagonal(&self->rotation, 1.0f);
    self->velocity = origin;
    self->spin = origin;
    CALL(self, TABLE(self)->moved);
    CALL(self, TABLE(self)->update);
}
