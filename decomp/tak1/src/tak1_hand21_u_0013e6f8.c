#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad_00[4];
    s32 number; /* 0x04 */
} Level;
typedef struct {
    u8 pad_000[0x21c];
    s32 level; /* 0x21c */
} World;

extern s32 av1_gp_00421628;     /* the saved game */
extern u8 av1_g_00444350[];     /* every kind of object */
extern const char av1_g_00421b50[];
extern void av1_fn_001238f8(void *counters, const char *name);
extern void av1_fn_0011d5b8(const char *file);                             /* loads the pictures of a file */
extern void av1_fn_0013e358(void *world);
extern const char *av1_fn_0018f3e0(s32 number);                            /* the name of a numbered kind of object */
extern s32 av1_fn_002c4b80(void *kinds, const char *name, s32 a2);         /* finds a kind of object, loading it */
extern s32 av1_fn_0028c110(const char *file, s32 a1, s32 a2);              /* loads a model, animation or picture file */
extern s32 av1_fn_00286fa8(const char *file, s32 a1, s32 a2);              /* loads a .var file */

/* Files and kinds of objects. */
extern const char av1_g_003f1308[];
extern const char av1_g_003f1328[];
extern const char av1_g_003f1368[];
extern const char av1_g_003f1388[];
extern const char av1_g_003f13a0[];
extern const char av1_g_003f2198[];
extern const char av1_g_003f2370[];
extern const char av1_g_003f2398[];
extern const char av1_g_003f23b8[];
extern const char av1_g_003f23d8[];
extern const char av1_g_003f23f8[];
extern const char av1_g_003f2410[];
extern const char av1_g_003f2428[];
extern const char av1_g_003f2440[];
extern const char av1_g_003f2458[];
extern const char av1_g_003f2470[];
extern const char av1_g_003f2490[];
extern const char av1_g_003f24b0[];
extern const char av1_g_003f24d0[];
extern const char av1_g_003f24f0[];
extern const char av1_g_003f2510[];
extern const char av1_g_003f2530[];
extern const char av1_g_003f2550[];
extern const char av1_g_003f2570[];
extern const char av1_g_003f2590[];
extern const char av1_g_003f25a8[];
extern const char av1_g_003f25c0[];
extern const char av1_g_003f25d8[];
extern const char av1_g_003f25f8[];
extern const char av1_g_003f2610[];
extern const char av1_g_003f2628[];
extern const char av1_g_003f2640[];
extern const char av1_g_003f2668[];
extern const char av1_g_003f2690[];
extern const char av1_g_003f26b0[];
extern const char av1_g_003f26c8[];
extern const char av1_g_003f26e0[];
extern const char av1_g_003f26f8[];
extern const char av1_g_003f2718[];
extern const char av1_g_003f2738[];
extern const char av1_g_003f2758[];
extern const char av1_g_003f2778[];
extern const char av1_g_003f2798[];
extern const char av1_g_003f27b8[];
extern const char av1_g_003f27d8[];
extern const char av1_g_003f2800[];
extern const char av1_g_003f2818[];
extern const char av1_g_003f2830[];
extern const char av1_g_003f2850[];
extern const char av1_g_003f2870[];
extern const char av1_g_003f2890[];
extern const char av1_g_003f28b8[];
extern const char av1_g_003f28d0[];
extern const char av1_g_003f28f0[];
extern const char av1_g_003f2910[];
extern const char av1_g_003f2930[];
extern const char av1_g_003f2950[];
extern const char av1_g_003f2968[];
extern const char av1_g_003f2980[];
extern const char av1_g_003f2998[];
extern const char av1_g_003f29b8[];
extern const char av1_g_003f29d8[];
extern const char av1_g_003f29f0[];
extern const char av1_g_003f2a18[];
extern const char av1_g_003f2a30[];
extern const char av1_g_003f2a50[];
extern const char av1_g_003f2a68[];
extern const char av1_g_003f2a88[];
extern const char av1_g_003f2aa8[];
extern const char av1_g_003f2ac0[];
extern const char av1_g_003f2ad8[];
extern const char av1_g_003f2af8[];
extern const char av1_g_003f2b18[];
extern const char av1_g_003f2b38[];
extern const char av1_g_003f2b58[];
extern const char av1_g_003f2b80[];
extern const char av1_g_003f2b98[];
extern const char av1_g_003f2bb0[];
extern const char av1_g_003f2bc8[];
extern const char av1_g_003f2be0[];
extern const char av1_g_003f2bf8[];
extern const char av1_g_003f2c20[];
extern const char av1_g_003f2c48[];
extern const char av1_g_003f2c70[];
extern const char av1_g_003f2c88[];
extern const char av1_g_003f2cb0[];
extern const char av1_g_003f2cd8[];
extern const char av1_g_003f2d00[];
extern const char av1_g_003f2d18[];
extern const char av1_g_003f2d40[];
extern const char av1_g_003f2d68[];
extern const char av1_g_003f2d90[];
extern const char av1_g_003f2db0[];
extern const char av1_g_003f2dd0[];
extern const char av1_g_003f2df0[];
extern const char av1_g_003f2e08[];
extern const char av1_g_003f2e28[];
extern const char av1_g_003f2e48[];
extern const char av1_g_003f2e68[];
extern const char av1_g_003f2e80[];
extern const char av1_g_003f2e98[];
extern const char av1_g_003f2ec0[];
extern const char av1_g_003f2ed8[];
extern const char av1_g_003f2ef8[];
extern const char av1_g_003f2f20[];
extern const char av1_g_003f2f40[];
extern const char av1_g_003f2f58[];
extern const char av1_g_003f2f70[];
extern const char av1_g_003f2f90[];
extern const char av1_g_003f2fb0[];
extern const char av1_g_003f2fd0[];
extern const char av1_g_003f2ff8[];
extern const char av1_g_003f3010[];
extern const char av1_g_003f3030[];
extern const char av1_g_003f3058[];
extern const char av1_g_003f3080[];
extern const char av1_g_003f30a8[];
extern const char av1_g_003f30c8[];
extern const char av1_g_003f30e0[];
extern const char av1_g_003f30f8[];
extern const char av1_g_003f3110[];
extern const char av1_g_003f3128[];
extern const char av1_g_003f3140[];
extern const char av1_g_003f3158[];
extern const char av1_g_003f3178[];
extern const char av1_g_003f3198[];
extern const char av1_g_003f31b8[];
extern const char av1_g_003f31d8[];
extern const char av1_g_003f3200[];
extern const char av1_g_003f3218[];
extern const char av1_g_003f3240[];
extern const char av1_g_003f3258[];
extern const char av1_g_003f3280[];
extern const char av1_g_003f32a0[];
extern const char av1_g_003f32c0[];
extern const char av1_g_00420c28[];
extern const char av1_g_00421b80[];
extern const char av1_g_00421ba0[];
extern const char av1_g_00421bb0[];
extern const char av1_g_00421bc0[];
extern const char av1_g_00421bd0[];
extern const char av1_g_00421dd0[];
extern const char av1_g_00422440[];
extern const char av1_g_00422450[];
extern const char av1_g_00422460[];
extern const char av1_g_00422470[];
extern const char av1_g_00422478[];
extern const char av1_g_00422488[];
extern const char av1_g_00422490[];
extern const char av1_g_00422498[];
extern const char av1_g_004224a8[];
extern const char av1_g_004224b8[];
extern const char av1_g_004224c8[];
extern const char av1_g_004224d0[];
extern const char av1_g_004224e0[];
extern const char av1_g_004224f0[];
extern const char av1_g_00422500[];
extern const char av1_g_00422510[];
extern const char av1_g_00422520[];
extern const char av1_g_00422530[];
extern const char av1_g_00422540[];
extern const char av1_g_00422550[];
extern const char av1_g_00422560[];
extern const char av1_g_00422570[];
extern const char av1_g_00422580[];
extern const char av1_g_00422590[];
extern const char av1_g_004225a0[];
extern const char av1_g_004225b0[];
extern const char av1_g_004225c0[];
extern const char av1_g_004225d0[];
extern const char av1_g_004225e0[];
extern const char av1_g_004225f0[];
extern const char av1_g_00422600[];
extern const char av1_g_00422610[];
extern const char av1_g_00422620[];
extern const char av1_g_00422628[];
extern const char av1_g_00422638[];
extern const char av1_g_00422648[];
extern const char av1_g_00422650[];
extern const char av1_g_00422660[];
extern const char av1_g_00422670[];
extern const char av1_g_00422680[];
extern const char av1_g_00422690[];
extern const char av1_g_004226a0[];
extern const char av1_g_004226b0[];
extern const char av1_g_004226b8[];
extern const char av1_g_004226c8[];
extern const char av1_g_004226d8[];
extern const char av1_g_004226e8[];
extern const char av1_g_004226f0[];
extern const char av1_g_004226f8[];
extern const char av1_g_00422708[];
extern const char av1_g_00422710[];
extern const char av1_g_00422720[];
extern const char av1_g_00422730[];
extern const char av1_g_00422740[];
extern const char av1_g_00422750[];
extern const char av1_g_00422760[];
extern const char av1_g_00422768[];
extern const char av1_g_00422778[];

static __inline__ s32 number_of(const World *self) { return ((const Level *)PS2_PTR(self->level))->number; }
/* Load a kind of object by name or number, a file, or a .var file, before the level needs it. */
static __inline__ void preload_object(const char *kind) { av1_fn_002c4b80(av1_g_00444350, kind, 0); }
static __inline__ void preload_numbered(s32 number) { av1_fn_002c4b80(av1_g_00444350, av1_fn_0018f3e0(number), 0); }
static __inline__ void preload_file(const char *file) { av1_fn_0028c110(file, 0, 0); }
static __inline__ void preload_var_file(const char *file) { av1_fn_00286fa8(file, 0, 0); }

/* Loads what a level needs before it starts: what every level has, then what only this one has. */
void func_0013E6F8(World *self) {
    av1_fn_001238f8((u8 *)PS2_PTR(av1_gp_00421628) + 0x104, av1_g_00421b50);
    preload_numbered(18);
    preload_object(av1_g_00421ba0);
    preload_object(av1_g_00421bb0);
    preload_object(av1_g_00421bc0);
    preload_object(av1_g_00421bd0);
    preload_object(av1_g_00421b80);
    preload_file(av1_g_003f1368);
    preload_file(av1_g_003f1308);
    preload_file(av1_g_003f1328);
    preload_file(av1_g_003f2370);
    preload_var_file(av1_g_00422440);
    preload_var_file(av1_g_00422450);
    preload_var_file(av1_g_00422460);
    preload_object(av1_g_00422470);
    preload_object(av1_g_00422478);
    preload_file(av1_g_003f2398);
    preload_file(av1_g_003f23b8);
    preload_file(av1_g_003f23d8);
    preload_var_file(av1_g_003f23f8);
    preload_var_file(av1_g_003f2410);
    preload_var_file(av1_g_003f2428);
    preload_var_file(av1_g_003f2440);
    preload_object(av1_g_00422488);
    preload_numbered(4);
    preload_numbered(11);
    switch (number_of(self)) {
    case 5: /* caged juju and its props */
        preload_numbered(14);
        preload_file(av1_g_003f2458);
        preload_file(av1_g_003f2470);
        preload_file(av1_g_003f2490);
        preload_file(av1_g_003f24b0);
        preload_file(av1_g_003f24d0);
        preload_file(av1_g_003f24f0);
        preload_file(av1_g_003f2510);
        preload_file(av1_g_003f2530);
        preload_file(av1_g_003f2550);
        preload_file(av1_g_003f2570);
        preload_var_file(av1_g_003f2590);
        preload_var_file(av1_g_003f25a8);
        preload_var_file(av1_g_003f25c0);
        break;
    case 15: /* fire and water puddles, flying gremlins */
        preload_file(av1_g_003f25d8);
        preload_numbered(16);
        preload_numbered(17);
        preload_object(av1_g_00422490);
        preload_object(av1_g_00422498);
        preload_var_file(av1_g_003f25f8);
        preload_var_file(av1_g_003f2610);
        preload_file(av1_g_003f2628);
        preload_file(av1_g_003f2640);
        preload_file(av1_g_003f2668);
        preload_file(av1_g_004224a8);
        break;
    case 46: /* sun sprites and the phoenix */
        preload_object(av1_g_00421dd0);
        preload_object(av1_g_004224b8);
        preload_file(av1_g_003f2690);
        preload_object(av1_g_004224c8);
        preload_var_file(av1_g_003f26b0);
        preload_var_file(av1_g_003f26c8);
        preload_var_file(av1_g_003f26e0);
        preload_file(av1_g_003f26f8);
        preload_file(av1_g_003f2718);
        preload_file(av1_g_003f2738);
        av1_fn_0011d5b8(av1_g_003f2758);
        break;
    case 29: /* fire and water puddles */
        preload_file(av1_g_003f25d8);
        preload_numbered(16);
        preload_numbered(17);
        preload_object(av1_g_00422490);
        preload_var_file(av1_g_003f25f8);
        preload_var_file(av1_g_003f2610);
        break;
    case 11: /* the dance */
        preload_file(av1_g_003f2778);
        preload_file(av1_g_003f2798);
        preload_file(av1_g_003f27b8);
        preload_object(av1_g_004224d0);
        preload_file(av1_g_003f27d8);
        av1_fn_0011d5b8(av1_g_003f2800);
        preload_object(av1_g_00421dd0);
        preload_var_file(av1_g_003f2818);
        preload_file(av1_g_004224a8);
        break;
    case 14: /* the fish and dinky jujus */
        preload_file(av1_g_003f2830);
        preload_file(av1_g_003f2850);
        preload_file(av1_g_003f2870);
        preload_file(av1_g_003f2890);
        preload_file(av1_g_003f28b8);
        preload_file(av1_g_003f28d0);
        preload_file(av1_g_003f28f0);
        preload_file(av1_g_003f2910);
        preload_file(av1_g_003f2930);
        break;
    case 0: /* dinky jujus */
        preload_file(av1_g_003f28b8);
        preload_file(av1_g_003f28d0);
        preload_file(av1_g_003f28f0);
        preload_file(av1_g_003f2910);
        break;
    case 6: /* the two-headed juju */
        preload_numbered(5);
        preload_object(av1_g_004224e0);
        preload_var_file(av1_g_004224f0);
        preload_var_file(av1_g_00422500);
        preload_var_file(av1_g_003f2950);
        preload_var_file(av1_g_003f2968);
        preload_var_file(av1_g_00422510);
        preload_var_file(av1_g_003f2980);
        break;
    case 7: /* chicken suit and the two-headed juju */
        preload_numbered(5);
        preload_numbered(13);
        preload_file(av1_g_003f2998);
        preload_file(av1_g_003f29b8);
        preload_object(av1_g_004224d0);
        preload_file(av1_g_003f27d8);
        preload_object(av1_g_004224e0);
        preload_var_file(av1_g_004224f0);
        preload_var_file(av1_g_00422500);
        preload_var_file(av1_g_003f2950);
        preload_var_file(av1_g_003f2968);
        preload_var_file(av1_g_00422510);
        preload_var_file(av1_g_003f2980);
        break;
    case 8: /* eggs, balloon, pins and needles */
    case 40:
        preload_file(av1_g_003f29d8);
        preload_numbered(5);
        preload_numbered(6);
        preload_object(av1_g_00421dd0);
        preload_object(av1_g_00422520);
        preload_file(av1_g_004224a8);
        preload_object(av1_g_00422530);
        preload_file(av1_g_003f29f0);
        preload_var_file(av1_g_00422540);
        preload_var_file(av1_g_00422550);
        preload_var_file(av1_g_00422560);
        preload_var_file(av1_g_00422570);
        preload_var_file(av1_g_00422580);
        preload_var_file(av1_g_00422590);
        preload_var_file(av1_g_004225a0);
        preload_file(av1_g_003f2a18);
        preload_file(av1_g_003f2a30);
        break;
    case 21: /* the village */
        preload_var_file(av1_g_003f2198);
        break;
    case 1: /* the junior juju */
        preload_object(av1_g_004224d0);
        preload_file(av1_g_003f27d8);
        break;
    case 13: /* snow */
    case 17:
        av1_fn_0011d5b8(av1_g_003f2a50);
        break;
    case 18: /* the spirit world: strong gremlins and the dead juju */
        preload_file(av1_g_003f2a68);
        preload_file(av1_g_003f2a88);
        preload_file(av1_g_003f2aa8);
        preload_file(av1_g_003f2ac0);
        preload_file(av1_g_003f2ad8);
        preload_file(av1_g_003f2af8);
        preload_file(av1_g_003f2b18);
        preload_file(av1_g_003f2b38);
        preload_file(av1_g_003f2b58);
        preload_var_file(av1_g_003f2b80);
        preload_var_file(av1_g_003f2b98);
        preload_var_file(av1_g_003f2bb0);
        preload_numbered(31);
        preload_numbered(32);
        preload_object(av1_g_004225b0);
        preload_var_file(av1_g_004225c0);
        preload_var_file(av1_g_003f2bc8);
        preload_file(av1_g_003f2be0);
        preload_object(av1_g_004225d0);
        preload_file(av1_g_003f2bf8);
        preload_file(av1_g_003f2c20);
        preload_file(av1_g_003f2c48);
        preload_object(av1_g_003f2c70);
        preload_object(av1_g_004225e0);
        preload_object(av1_g_004225f0);
        preload_object(av1_g_00422600);
        preload_var_file(av1_g_00422610);
        preload_object(av1_g_00422620);
        preload_object(av1_g_004224d0);
        preload_object(av1_g_00422628);
        preload_file(av1_g_003f2c88);
        preload_file(av1_g_003f2cb0);
        preload_file(av1_g_003f2cd8);
        break;
    case 4: /* the junior juju */
        preload_file(av1_g_003f2d00);
        preload_file(av1_g_003f2d18);
        preload_file(av1_g_003f2d40);
        preload_file(av1_g_003f2d68);
        preload_numbered(10);
        break;
    case 3: /* the mummy king, the dead juju and rhinos */
    case 38:
        preload_object(av1_g_00422638);
        preload_file(av1_g_003f2d18);
        preload_file(av1_g_003f2d40);
        preload_file(av1_g_003f2d68);
        preload_object(av1_g_00422648);
        preload_file(av1_g_003f2d90);
        preload_file(av1_g_003f2db0);
        preload_file(av1_g_003f2dd0);
        preload_object(av1_g_00422650);
        preload_object(av1_g_003f2df0);
        preload_object(av1_g_00422628);
        preload_file(av1_g_003f2e08);
        preload_file(av1_g_003f2e28);
        preload_file(av1_g_003f2e48);
        preload_object(av1_g_00422660);
        preload_object(av1_g_00422670);
        preload_object(av1_g_00422680);
        preload_var_file(av1_g_00422690);
        preload_var_file(av1_g_004226a0);
        preload_object(av1_g_00420c28);
        preload_object(av1_g_004226b0);
        preload_file(av1_g_003f2e68);
        preload_file(av1_g_003f2e80);
        break;
    case 9: /* exploding cactus */
        preload_object(av1_g_004226b8);
        preload_object(av1_g_004226c8);
        preload_file(av1_g_003f2e98);
        preload_file(av1_g_003f2ec0);
        /* fall through */
    case 39: /* the two-headed juju */
        preload_file(av1_g_003f2ed8);
        preload_file(av1_g_003f2ef8);
        break;
    case 16: /* the juju cage and flying gremlins */
        preload_file(av1_g_003f2470);
        preload_file(av1_g_003f2f20);
        preload_file(av1_g_003f2458);
        preload_file(av1_g_003f2490);
        preload_file(av1_g_003f2628);
        preload_file(av1_g_003f2640);
        preload_file(av1_g_003f2668);
        break;
    case 12: /* magic plants and Tlaloc */
    case 45:
        preload_file(av1_g_003f2f40);
        preload_file(av1_g_003f2f58);
        preload_object(av1_g_004226d8);
        preload_object(av1_g_00422620);
        preload_file(av1_g_003f2f70);
        preload_file(av1_g_003f2f90);
        preload_file(av1_g_003f2fb0);
        break;
    case 44: /* sheep, cactus and strong gremlins */
        preload_numbered(5);
        preload_numbered(31);
        preload_object(av1_g_004226b8);
        preload_object(av1_g_004226c8);
        preload_object(av1_g_00422498);
        preload_object(av1_g_004226e8);
        preload_object(av1_g_004226d8);
        preload_file(av1_g_003f29d8);
        preload_file(av1_g_003f2fd0);
        preload_file(av1_g_003f2ff8);
        preload_file(av1_g_003f2628);
        preload_file(av1_g_003f2640);
        preload_file(av1_g_003f2668);
        preload_var_file(av1_g_003f2590);
        preload_var_file(av1_g_003f25a8);
        preload_var_file(av1_g_003f25c0);
        preload_object(av1_g_004225d0);
        preload_file(av1_g_003f2bf8);
        preload_file(av1_g_003f2c20);
        preload_file(av1_g_003f2c48);
        preload_object(av1_g_003f2c70);
        preload_object(av1_g_004225e0);
        preload_object(av1_g_004225f0);
        preload_object(av1_g_00422600);
        preload_var_file(av1_g_00422610);
        break;
    case 19: /* the fight with Tlaloc and all his animals */
        preload_object(av1_g_00422620);
        preload_file(av1_g_003f2f70);
        preload_file(av1_g_003f2f90);
        preload_file(av1_g_003f2fb0);
        preload_file(av1_g_003f3010);
        preload_object(av1_g_004226f0);
        preload_file(av1_g_003f3030);
        preload_file(av1_g_003f3058);
        preload_file(av1_g_003f3080);
        preload_file(av1_g_003f30a8);
        preload_object(av1_g_004226b0);
        preload_file(av1_g_003f2e68);
        preload_file(av1_g_003f2e80);
        preload_object(av1_g_004226e8);
        preload_object(av1_g_004226f8);
        preload_file(av1_g_003f13a0);
        preload_file(av1_g_003f1388);
        preload_var_file(av1_g_003f25c0);
        preload_var_file(av1_g_003f2590);
        preload_var_file(av1_g_003f25a8);
        preload_object(av1_g_00422708);
        preload_file(av1_g_003f30c8);
        preload_file(av1_g_003f30e0);
        preload_var_file(av1_g_00422710);
        preload_var_file(av1_g_00422720);
        preload_var_file(av1_g_00422730);
        preload_var_file(av1_g_00422740);
        preload_object(av1_g_00422750);
        preload_object(av1_g_003f30f8);
        preload_file(av1_g_003f3110);
        preload_file(av1_g_003f3128);
        preload_file(av1_g_003f3140);
        preload_file(av1_g_003f3158);
        preload_file(av1_g_003f3178);
        preload_object(av1_g_004224d0);
        preload_file(av1_g_003f3198);
        preload_object(av1_g_004226d8);
        preload_object(av1_g_00422760);
        break;
    default:
        break;
    }
    switch (number_of(self)) { /* levels with water */
    case 0:
    case 1:
    case 5:
    case 6:
    case 7:
    case 9:
    case 14:
    case 21:
        preload_file(av1_g_003f31b8);
        preload_file(av1_g_003f31d8);
        preload_file(av1_g_003f3200);
        preload_file(av1_g_003f3218);
        preload_file(av1_g_003f3240);
        preload_file(av1_g_003f3258);
        break;
    default:
        break;
    }
    switch (number_of(self)) { /* levels with plant men */
    case 3:
    case 6:
    case 7:
    case 9:
    case 12:
    case 19:
    case 20:
        preload_object(av1_g_00422768);
        preload_object(av1_g_00422778);
        preload_file(av1_g_003f3280);
        preload_file(av1_g_003f32a0);
        preload_file(av1_g_003f2f40);
        av1_fn_0011d5b8(av1_g_003f32c0);
        break;
    default:
        break;
    }
    av1_fn_0013e358(self);
}
