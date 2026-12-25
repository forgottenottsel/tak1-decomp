#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern const char av1_g_0041d948[];
extern void av1_fn_00370208(void *self, const char *message);

/* Reports an error of the decoder. */
void func_003709F8(void *self) {
    av1_fn_00370208(self, av1_g_0041d948);
}
