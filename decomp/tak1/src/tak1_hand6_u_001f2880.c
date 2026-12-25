#include "ps2_types.h"

typedef struct OPENTAK_MAY_ALIAS { s32 w[2]; } pmf_001f2880;

extern s32 av1_fn_001f2098(void);
extern u8 av1_g_00402b58[];
extern u8 av1_g_00402c48[];
extern u8 av1_g_00402c60[];
extern u8 av1_g_00426c98[];
extern u8 av1_g_00426ca0[];

/* Constructor: runs the base constructor, then sets the vtables and two member-function callbacks bound to this object. */
u8 *func_001F2880(u8 *self) {
    pmf_001f2880 p0, p1;
    u8 *s = self;
    u8 *vt0;
    u8 *vt1;
    av1_fn_001f2098();
    vt0 = av1_g_00402b58;
    vt1 = av1_g_00402c60;
    p0 = *(pmf_001f2880 *)av1_g_00426c98;
    *(u8 **)(s + 4) = vt0;
    *(u8 **)(s + 184) = vt1;
    *(u8 **)(s + 188) = s;
    *(pmf_001f2880 *)(s + 192) = p0;
    p1 = *(pmf_001f2880 *)av1_g_00426ca0;
    *(u8 **)(s + 200) = av1_g_00402c48;
    *(u8 **)(s + 204) = s;
    *(pmf_001f2880 *)(s + 208) = p1;
    *(s32 *)(s + 216) = -1;
    return s;
}
