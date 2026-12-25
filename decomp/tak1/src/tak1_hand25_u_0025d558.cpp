#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Start-up of a file's global objects (__static_initialization_and_destruction_0 of 0x25d558): a table of twelve
 * points on the unit circle and three arrays whose empty constructors leave only their counting loops. */

/* Elements whose constructors leave them as they are. */
struct Element {
    u8 unused[0x10];
    Element() {}
};
struct Triple {
    Element points[3];
    Triple() {}
};

struct Point {
    ps2_u128 q;
    Point(f32 x, f32 y, f32 z) {
        ps2_u128 v;
        PS2_MMI_PEXTLW_NV(v, z, x);
        PS2_MMI_PEXTLW_NV(v, y, v);
        q = v;
    }
};

extern "C" {
extern const f32 av1_g_00428b20; /* 0.0f, the cosine of a right angle */
}

#define COS30 0.866f

static Element first[256];
/* twelve points on a circle of radius 1 */
Point av1_g_00436870[12] = {
    Point(1.0f, 0.0f, 0.0f), Point(COS30, 0.5f, 0.0f), Point(0.5f, COS30, 0.0f), Point(0.0f, 1.0f, 0.0f),
    Point(-0.5f, COS30, 0.0f), Point(-COS30, 0.5f, 0.0f), Point(-1.0f, 0.0f, 0.0f), Point(-COS30, -0.5f, 0.0f),
    Point(-0.5f, -COS30, 0.0f), Point(av1_g_00428b20, -1.0f, 0.0f), Point(0.5f, -COS30, 0.0f), Point(COS30, -0.5f, 0.0f),
};
static Element second[32];
static Triple third[3];
