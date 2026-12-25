#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* The state of the file that is being read. */
typedef struct {
    s32 file;    /* 0x00: -1 when none is open */
    s32 size;    /* 0x04: -1 when it is not known */
    s32 at;      /* 0x08 */
    s32 on_disc; /* 0x0c */
} Reader;

extern u8 av1_g_00456840[];
#define READER ((Reader *)(void *)av1_g_00456840)
extern const char av1_g_0042c278[] __attribute__((aligned(8))); /* "host0" */
#define HOST_SIZE 6
extern const char av1_g_0042c250[]; /* "cdrom0" */
extern const char av1_g_0042c258[];
extern const char av1_g_0042c260[]; /* ";1" */
extern const char av1_g_0042c268[]; /* format */
extern const char av1_g_0042c270[]; /* "%s:%s" */
extern u8 av1_g_0041e8a9[]; /* the kinds of the characters */
#define SMALL_LETTER 2
extern s32 av1_gp_0042c248;
extern char *av1_fn_00385278(const char *text, s32 letter); /* strchr */
extern void *av1_fn_00381908(char *to, const char *from, s32 count); /* strncpy */
extern s32 av1_fn_003811d0(const char *text, const char *other); /* strcmp */
extern s32 av1_fn_00381438(const char *text); /* strlen */
extern s32 av1_fn_003821d0(char *to, const char *format, ...); /* sprintf */
extern s32 av1_fn_0035e1c0(s32 slot, const char *path, s32 mode);
extern s32 av1_fn_0035da78(s32 mode);

static __inline__ s32 capital(s32 letter) {
    return av1_g_0041e8a9[letter] & SMALL_LETTER ? letter - 32 : letter;
}

/* Opens a file to read; a path without a device is on the host. */
s32 func_00369838(const char *path) {
    char name[256];
    char device[64];
    char *rest;
    const char *version;
    s32 count;
    s32 length;
    s32 i;

    READER->at = 0;
    READER->size = -1;
    READER->file = -1;
    rest = av1_fn_00385278(path, ':');
    if (rest) {
        count = (s32)(rest - path);
        av1_fn_00381908(device, path, count);
        device[count] = 0;
        rest++;
        if (av1_fn_003811d0(device, av1_g_0042c250) == 0) {
            length = av1_fn_00381438(rest);
            READER->on_disc = 1;
            for (i = 0; i < length; i++) {
                if (rest[i] == '/') rest[i] = '\\';
                rest[i] = (char)capital(rest[i]);
            }
            if (av1_fn_00385278(path, ';')) version = av1_g_0042c258;
            else version = av1_g_0042c260;
            av1_fn_003821d0(name, av1_g_0042c268, rest, version);
        } else {
            READER->on_disc = 0;
            av1_fn_003821d0(name, av1_g_0042c270, device, rest);
        }
    } else {
        __builtin_memcpy(device, av1_g_0042c278, HOST_SIZE);
        READER->on_disc = 0;
        av1_fn_003821d0(name, av1_g_0042c270, device, path);
    }
    READER->file = av1_fn_0035e1c0(-1, name, 0);
    av1_fn_0035da78(0);
    av1_gp_0042c248 = 0;
    return 1;
}
