#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[8]; s16 release_delta; s16 pad0a; s32 release; } Methods;
typedef struct { u8 pad00[8]; s32 methods; } Pool;
typedef struct { u8 pad00[0x10]; s32 methods; } Loader;

enum { FREE_MEMORY = 1, RELEASE_ALL = 3 };

extern s32 av1_gp_00425f28;   /* how many owners the shared objects have */
extern s32 av1_gp_00425f2c;
extern s32 av1_g_0042d284;  /* addresses of the shared loader and pool */
extern s32 av1_g_0042d288;
extern void av1_fn_0021d348(s32 object);
extern void av1_fn_002c6048(s32 object, s32 flags);
extern void av1_fn_0021d2b8(void *memory);

static __inline__ void release(s32 address, s32 methods_address) {
    const Methods *methods = (const Methods *)PS2_PTR(methods_address);
    PS2_CALLFN(void, (s32, s32), methods->release)(address + methods->release_delta, RELEASE_ALL);
}

/* Destroys an owner of the shared objects; the last one releases them. */
void func_001C57B0(s32 *self, s32 flags) {
    if (*self) {
        av1_fn_0021d348(*self);
        *self = 0;
    }
    if (av1_gp_00425f28 == 1) {
        if (av1_gp_00425f2c) av1_fn_002c6048(av1_gp_00425f2c, RELEASE_ALL);
        if (av1_g_0042d284) release(av1_g_0042d284, ((const Loader *)PS2_PTR(av1_g_0042d284))->methods);
        if (av1_g_0042d288) release(av1_g_0042d288, ((const Pool *)PS2_PTR(av1_g_0042d288))->methods);
    }
    if (--av1_gp_00425f28 < 0) av1_gp_00425f28 = 0;
    if (flags & FREE_MEMORY) av1_fn_0021d2b8(self);
}
