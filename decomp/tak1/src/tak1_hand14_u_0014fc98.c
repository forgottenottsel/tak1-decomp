#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

extern u32 av1_fn_002dcd88(void *model, const char *name, u8 *bone);
/* "head" */
extern const char av1_g_00420af0[];
/* "blowgun" */
extern const char av1_g_00420c28[];
/* "rattle" */
extern const char av1_g_00421d50[];
/* "club" */
extern const char av1_g_00421d58[];
/* "handleft" */
extern const char av1_g_00422f30[];
/* "handright" */
extern const char av1_g_00422f40[];
/* "cannon" */
extern const char av1_g_00422f50[];
/* "mouth" */
extern const char av1_g_00422f58[];
/* "at eyeball" */
extern const char av1_g_00422f60[];
/* "eyeball" */
extern const char av1_g_00422f70[];
/* "main" */
extern const char av1_g_00422f78[];
/* "Barrel" */
extern const char av1_g_00422f80[];
/* "Pelvis" */
extern const char av1_g_00422f88[];
/* "Staff" */
extern const char av1_g_00422f90[];
/* "jaw" */
extern const char av1_g_00422f98[];

typedef struct { u8 pad00[0xc]; char bone_name[1]; } Weapon;

/* The number of the bone that a kind of attachment hangs on, or 0. */
u8 func_0014FC98(const Weapon *self, void *model, u32 kind) {
    u8 bone = 0;
    switch (kind) {
        case 0:
            if (bone == 0) av1_fn_002dcd88(model, av1_g_00422f30, &bone);
            break;
        case 1:
            if (bone == 0) av1_fn_002dcd88(model, av1_g_00422f40, &bone);
            break;
        case 5:
            av1_fn_002dcd88(model, av1_g_00422f50, &bone);
            break;
        case 2:
            av1_fn_002dcd88(model, av1_g_00422f58, &bone);
            break;
        case 14:
            av1_fn_002dcd88(model, av1_g_00420c28, &bone);
            break;
        case 3:
            av1_fn_002dcd88(model, av1_g_00422f60, &bone);
            if (bone == 0) av1_fn_002dcd88(model, av1_g_00422f70, &bone);
            break;
        case 4:
            av1_fn_002dcd88(model, av1_g_00422f78, &bone);
            break;
        case 6:
            av1_fn_002dcd88(model, self->bone_name, &bone);
            break;
        case 7:
            av1_fn_002dcd88(model, av1_g_00421d50, &bone);
            break;
        case 8:
            av1_fn_002dcd88(model, av1_g_00420af0, &bone);
            break;
        case 9:
            av1_fn_002dcd88(model, av1_g_00422f80, &bone);
            break;
        case 10:
            av1_fn_002dcd88(model, av1_g_00422f88, &bone);
            break;
        case 11:
            av1_fn_002dcd88(model, av1_g_00422f90, &bone);
            break;
        case 13:
            av1_fn_002dcd88(model, av1_g_00422f98, &bone);
            break;
        case 12:
            av1_fn_002dcd88(model, av1_g_00421d58, &bone);
            break;
    }
    return bone;
}
