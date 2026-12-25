#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 delta; s16 pad02; s32 call; } Virtual;
typedef struct { Virtual type; Virtual destroy; } ObjectTable;
typedef struct { u8 pad000[0x1a0]; s32 table; } Object; /* 0x1a0: ObjectTable */

extern s32 av1_gp_00421508;    /* Object */
extern s32 av1_gp_00421548[4]; /* Object, one for each player */
extern s32 av1_gp_00421598[4]; /* Object, one for each player */

static __inline__ void object_delete(s32 object) {
    const Virtual *destroy = &((const ObjectTable *)PS2_PTR(((const Object *)PS2_PTR(object))->table))->destroy;
    PS2_CALLFN(void, (s32, s32), destroy->call)(object + destroy->delta, 3);
}

/* Deletes the shared object and both objects of every player. */
void func_0011DB60(void) {
    s32 i;

    if (av1_gp_00421508) {
        object_delete(av1_gp_00421508);
        av1_gp_00421508 = 0;
    }
    for (i = 0; i < 4; i++) {
        if (av1_gp_00421548[i]) {
            object_delete(av1_gp_00421548[i]);
            av1_gp_00421548[i] = 0;
        }
        if (av1_gp_00421598[i]) {
            object_delete(av1_gp_00421598[i]);
            av1_gp_00421598[i] = 0;
        }
    }
}
