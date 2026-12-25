#include "ps2_types.h"


extern f32 av1_gp_0042bb34; /* direction sign */

/* Sets the direction sign for a movement mode; other modes leave it alone. */
void func_0034F4F8(u32 mode) {
    switch (mode) {
    case 0:
        av1_gp_0042bb34 = 0.0f;
        break;
    case 2:
        av1_gp_0042bb34 = -1.0f;
        break;
    case 1:
    case 3:
    case 4:
        av1_gp_0042bb34 = 1.0f;
        break;
    }
}
