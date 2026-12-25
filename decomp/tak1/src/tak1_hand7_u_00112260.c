#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

typedef struct { s16 delta; s16 index; s32 fn; } VEntry;
typedef struct { u8 pad0[8]; s32 vt; } Obj;
typedef struct { u8 pad0[0xb4]; s32 pending; u8 movie_on; } Game;

extern void av1_fn_00136f88(void *a0);
extern void *av1_fn_0021d158(s32 size);
extern void av1_fn_0034b9a8(void *a0, s32 a1, s32 a2, f32 a3, f32 a4);
extern void av1_fn_0034e128(void *a0);
extern void *av1_fn_00368128(void *a0);
extern void av1_fn_00368150(void *a0, s32 a1);
extern void av1_fn_00368230(void *a0, s32 a1);
extern void av1_fn_003682b8(void *a0, void *a1, s32 a2);
extern s32 av1_fn_00368378(void *a0, void *a1);
extern void av1_fn_00368528(void *a0);
extern s32 av1_fn_00381438(s32 a0);
extern s32 av1_g_003ded38[];
extern void *av1_g_00421628;
#define GAME ((Game *)av1_g_00421628)
extern void *av1_g_00421f38;
extern u8 *av1_g_0042b988;

/* Plays a movie to its end (or until it is skipped), then restarts the level music. */
void func_00112260(Obj *self, void *name) {
    u8 skip;
    void *movie;
    s32 track;

    GAME->movie_on = 1;
    PS2_CALLFN(void, (void *self), ((VEntry *)PS2_PTR(self->vt))[9].fn)((u8 *)self + ((VEntry *)PS2_PTR(self->vt))[9].delta);
    av1_fn_0034e128(av1_g_0042b988);
    movie = av1_fn_00368128(av1_fn_0021d158(20));
    skip = 0;
    av1_fn_003682b8(movie, name, 1);
    av1_fn_00368230(movie, 0);
    while (skip == 0 && av1_fn_00368378(movie, &skip) != 0) {
    }
    av1_fn_00368528(movie);
    if (movie != 0) {
        av1_fn_00368150(movie, 3);
    }
    GAME->movie_on = 0;
    track = av1_g_003ded38[2];
    if (av1_fn_00381438(track) != 0) {
        av1_fn_0034b9a8(av1_g_0042b988, track, 1, 4.0f, 0.0f);
    }
    av1_g_0042b988[0x7c] = 0;
    GAME->pending = 0;
    av1_fn_00136f88(av1_g_00421f38);
}
