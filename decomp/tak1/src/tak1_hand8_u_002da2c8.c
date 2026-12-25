#include "ps2_types.h"

extern void av1_fn_002daae8(void);
extern const char av1_g_0042aa08[]; /* "Controller" */
extern const char av1_g_0042aa18[];
extern const char av1_g_0042aa28[];
extern const char av1_g_0042aa38[];
extern const char av1_g_0042aa40[];
extern const char av1_g_0042aa48[];
extern const char av1_g_0042aa58[]; /* "Unknown" */

typedef struct {
    u8 pad_0000[0x4484];
    s32 id;
    s32 extended_id; /* negative when the device has none */
} Pad;

/* Name of the kind of controller that is plugged in; NULL when there is none. */
const char *func_002DA2C8(Pad *pad) {
    s32 type;

    av1_fn_002daae8();
    type = pad->extended_id;
    if (type < 0) {
        type = pad->id;
    }
    switch (type) {
    case -1:
        return NULL;
    case 4:
        return av1_g_0042aa08;
    case 7:
        return av1_g_0042aa18;
    case 0x99:
        return av1_g_0042aa28;
    case 5:
        return av1_g_0042aa38;
    case 2:
        return av1_g_0042aa40;
    case 6:
        return av1_g_0042aa48;
    case -2: /* listed separately in retail: its test order needs a case below -1, the exact value is not visible */
    default:
        return av1_g_0042aa58;
    }
}
