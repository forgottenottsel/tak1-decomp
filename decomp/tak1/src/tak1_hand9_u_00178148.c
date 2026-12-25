#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void *av1_fn_002be098(void *self, s32 idx);
extern void av1_fn_002bdfe0(void *self, s32 idx, f32 value);

typedef struct {
    u8 pad_00[0x40];
    ps2_u128 position; /* 0x40 */
} Entity_178148;

typedef struct {
    u8 pad_00[0xc8];
    s32 entity; /* 0xc8 */
} Script_178148;

static __inline__ f32 distance_178148(const ps2_u128 *a, const ps2_u128 *b) {
    ps2_u128 d, sum;
    PS2_VU0J_ACC(acc);
    s32 bits;
    f32 r;

    PS2_VU0J_ONE(sum);
    PS2_VU0J_V3(sub, xyzw, d, *a, *b);
    PS2_VU0J_V3(mul, xyzw, d, d, d);
    PS2_VU0J_ADDAY_T(acc, d);
    PS2_VU0J_MADDZK_T(sum, sum, acc, d);
    PS2_VU0J_QMFC2(bits, sum);
    PS2_FPU_MTC1(r, bits);
    PS2_FPU_SQRT_S(r, r);
    return r;
}

/* Script call: pops another object and pushes its distance from this one. */
void func_00178148(Script_178148 *self, s32 idx) {
    ps2_u128 ends[2];

    ends[0] = ((Entity_178148 *)av1_fn_002be098(self, idx))->position;
    ends[1] = ((Entity_178148 *)PS2_PTR(self->entity))->position;
    av1_fn_002bdfe0(self, idx, distance_178148(&ends[1], &ends[0]));
}
