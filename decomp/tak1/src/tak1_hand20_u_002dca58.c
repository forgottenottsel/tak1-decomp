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

static __inline__ void copy(Rotation *to, const Rotation *from) {
    to->m[0] = from->m[0];
    to->m[1] = from->m[1];
    to->m[2] = from->m[2];
    to->m[3] = from->m[3];
    to->m[4] = from->m[4];
    to->m[5] = from->m[5];
    to->m[6] = from->m[6];
    to->m[7] = from->m[7];
    to->m[8] = from->m[8];
}

static __inline__ ps2_u128 zero(void) { ps2_u128 v; PS2_MMI_ZERO_NV(v); return v; }

/* Puts the body at a place, turned as given and at rest. */
void func_002DCA58(Body *self, ps2_u128 position, const Rotation *rotation) {
    ps2_u128 rest = zero();

    self->position = position;
    copy(&self->rotation, rotation);
    self->velocity = rest;
    self->spin = rest;
    CALL(self, TABLE(self)->moved);
    CALL(self, TABLE(self)->update);
}
