#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_003811d0(const char *s1, const char *s2);
extern u8 av1_g_00424568[];
extern u8 av1_g_00424570[];
extern u8 av1_g_00424578[];
extern u8 av1_g_00424588[];

/* State name -> id: "fly" 0, "sleep" 1, "idle"/unknown/NULL 2, "inactive" 3. */
s32 func_001840B0(const char *name)
{
    if (name != 0) {
        if (av1_fn_003811d0(name, (const char *)av1_g_00424568) == 0) {
            return 0;
        }
        if (av1_fn_003811d0(name, (const char *)av1_g_00424570) != 0) {
            if (av1_fn_003811d0(name, (const char *)av1_g_00424578) == 0) {
                return 3;
            }
            if (av1_fn_003811d0(name, (const char *)av1_g_00424588) == 0) {
                return 1;
            }
        }
    }
    return 2;
}
