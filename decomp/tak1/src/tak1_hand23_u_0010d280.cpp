#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* An entry of a method table: what to add to the object's address, and the method. */
typedef struct { s16 delta; s16 index; s32 fn; } Method;

/* A way for a camera to move. */
typedef struct { u8 pad_00[0x28]; Method number; } ModeMethods;
typedef struct { u8 pad_00[0xc]; s32 methods; } Mode;
typedef struct {
    u8 pad_00[0x10];
    s32 mode;            /* 0x10: the one that is on, or 0 */
} Modes;
typedef struct {
    u8 pad_00[0x74];
    Modes modes;         /* 0x74 */
    u8 pad_88[0x68];
} Camera;

typedef struct {
    u8 pad_00[0x18];
    f32 near_distance;   /* 0x18 */
    f32 far_distance;    /* 0x1c */
} Player;

typedef struct {
    u8 pad_00[0x2c];
    u8 has_sound;        /* 0x2c */
    u8 pad_2d[7];
    u8 is_loud;          /* 0x34 */
} Settings;

/* What a film does */
#define HIDES_PLAY 0x1U
#define HID_PLAY 0x4U
#define WAS_LOUD 0x200U
#define IS_LOADING 0x400U
#define KEEPS_CAMERA 0x1000U
#define IS_SILENT 0x2000U
#define HAS_CAMERA 0x20000U

/* A film played by the game's own figures. */
typedef struct {
    s32 file;            /* 0x00: while it loads */
    s32 data;            /* 0x04 */
    s32 size;            /* 0x08 */
    s32 script;          /* 0x0c */
    s32 unk10;
    f32 start;           /* 0x14 */
    s32 unk18;
    f32 time;            /* 0x1c */
    s32 archive;         /* 0x20 */
    s32 unk24;
    u32 unk28;
    u32 flags;           /* 0x2c */
    u8 pad_30[0x10];
    s32 camera;          /* 0x40: its number */
    s32 old_mode;        /* 0x44: of the camera, before the film */
    u8 pad_48[8];
    ps2_u128 old_place;  /* 0x50 */
    f32 old_near;        /* 0x60 */
    f32 old_far;         /* 0x64 */
    u8 name;             /* 0x68 */
} Film;

extern "C" {
extern void av1_fn_0010cc50(void);
extern void av1_fn_0010d520(void *film, s32 force); /* ends a film */
extern s32 av1_fn_0010d750(void *film); /* sets a film up; 0 when that fails */
extern s32 av1_fn_0021b170(s32 file, s32 wait, s32 a2, s32 a3, void *info); /* whether a file has been read */
extern s32 av1_fn_0021b238(s32 file, s32 a1); /* closes a file */
extern s32 av1_fn_00226b80(void *modes, s32 number); /* finds a mode */
extern s32 av1_fn_00228ec8(s32 mode); /* where a mode has its camera */
extern void av1_fn_0028c068(s32 heap);
extern void av1_fn_0028c080(void);
extern void av1_fn_0028c0a8(void);
extern s32 av1_fn_0028c1f8(const void *name, s32 data, s32 size, s32 a3, s32 a4, s32 a5); /* opens an archive */
extern s32 av1_fn_0028d5c0(s32 type, const void *version, s32 archive, void *size); /* finds a part of an archive */
extern void av1_fn_0028d930(u8 on);
extern void av1_fn_002aced8(s32 player, s32 hidden);
extern s32 av1_fn_002ae140(s32 number); /* a player */
extern u8 av1_g_00420b48[];
extern const u8 av1_g_00420c30[]; /* "cutscene.cut" */
extern const u8 av1_g_00420c40[]; /* "1000" */
extern s32 av1_gp_00420b04;
extern s32 av1_g_0042820c; /* the cameras */
extern u8 av1_g_0042966c;
extern s32 av1_g_0043f9e8[];
extern u8 av1_g_00440c20[]; /* Settings */
}

enum { PART_FIGURES = 0x100, PART_SCRIPT = 0x403, MODE_FILM = 4 };

static __inline__ bool plays_loud(const Settings *settings) { return settings->has_sound && settings->is_loud; }

/* The number of the mode that is on, or 0. */
static __inline__ s32 modes_number(const Modes *modes) {
    const ModeMethods *methods;
    s32 mode = modes->mode;
    if (mode == 0) return 0;
    methods = (const ModeMethods *)PS2_PTR(((const Mode *)PS2_PTR(mode))->methods);
    return PS2_CALLFN(s32, (s32), methods->number.fn)(mode + methods->number.delta);
}

#define CAMERAS ((Camera *)PS2_PTR(av1_g_0042820c))

static __inline__ const Player *player_at(s32 i) { return (const Player *)PS2_PTR(av1_fn_002ae140(i)); }

static __inline__ s32 find_mode(Modes *modes, s32 number) { return av1_fn_00226b80(modes, number); }

/* Goes on with loading a film: when its file is there, opens it, keeps the camera to put back later, and starts.
 * Returns whether it started. */
extern "C" s32 avalanche_cutscene_0010D280(Film *self) {
    s32 info[4];

    if (!av1_fn_0021b170(self->file, 0, 0, 0, info)) return 0;
    self->flags &= ~IS_LOADING;
    av1_fn_0021b238(self->file, 0);
    self->file = 0;
    av1_fn_0028c080();
    av1_fn_0028c068(4);
    self->archive = av1_fn_0028c1f8(av1_g_00420c30, self->data, self->size, 0, 0, 0);
    av1_fn_0028c0a8();
    if (self->archive == 0) {
        av1_fn_0010d520(self, 1);
        return 0;
    }
    self->data = 0;
    self->name = av1_g_00420b48[0];
    if (plays_loud((const Settings *)(const void *)av1_g_00440c20)) self->flags |= WAS_LOUD;
    if (!(self->flags & KEEPS_CAMERA) && !(self->flags & HAS_CAMERA)) {
        self->old_mode = modes_number(&CAMERAS[self->camera].modes);
        self->old_place = *(const ps2_u128 *)PS2_PTR(av1_fn_00228ec8(find_mode(&CAMERAS[self->camera].modes, MODE_FILM)));
        self->old_near = player_at(0)->near_distance;
        self->old_far = player_at(0)->far_distance;
    }
    self->flags &= ~HAS_CAMERA;
    self->script = av1_fn_0028d5c0(PART_SCRIPT, av1_g_00420c40, self->archive, &info[1]);
    if (av1_fn_0028d5c0(PART_FIGURES, av1_g_00420c40, self->archive, 0)) av1_gp_00420b04 = self->archive;
    av1_fn_0010cc50();
    if (self->flags & IS_SILENT) {
        av1_fn_0028d930(1);
        av1_g_0042966c = 1;
    }
    if (!av1_fn_0010d750(self)) {
        av1_fn_0010d520(self, 1);
        return 0;
    }
    av1_fn_0028d930(0);
    av1_g_0042966c = 0;
    av1_g_0043f9e8[0] = 100000;
    if (self->flags & HIDES_PLAY) {
        av1_fn_002aced8(0, 1);
        self->flags |= HID_PLAY;
    }
    self->time = self->start;
    return 1;
}
