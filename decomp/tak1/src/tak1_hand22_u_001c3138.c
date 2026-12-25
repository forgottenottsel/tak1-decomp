#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 bytes[8]; } Pair;

typedef struct {
    Pair pair_00;
    u8 pad0008[4];
} Model;

typedef struct {
    u8 pad0000[0xc];
    s32 word_0c;
    u8 pad0010[0x6c];
    s32 word_7c;
    u8 pad0080[0x30];
    u8 draw[0x18];      /* 0xb0 */
    s32 owner;          /* 0xc8 */
    u8 pad00cc[0x34];
    s32 self;           /* 0x100 */
    u8 pad0104[4];
    u8 timer_a[0x14];   /* 0x108 */
    u8 timer_b[0x58];   /* 0x11c */
    s32 lights;         /* 0x174 */
    u8 pad0178[0x30];
    Pair pair_1a8;
    u8 pad01b0[0x10];
    s32 word_1c0;
    u8 pad01c4[0xc];
} Node;                 /* 0x1d0 */

typedef struct {
    u8 loaded;
    u8 pad0001[3];
    s32 node;
    s32 shadow;
} Slot;

typedef struct {
    s32 owner;
    s32 directory;
    Slot slots[1];
} Shifter;

/* file names of one form */

extern s32 av1_g_00444350[]; /* file system; its first word is the current directory */
extern const char av1_g_00420b48[];
extern const char av1_g_004221d8[]; /* ".dbl" */
/* The files of each form: five names a form. */
enum { FORM_MODEL, FORM_TEXTURE, FORM_BONES, FORM_CONFIG };
extern const s32 av1_g_0040aa68[][5];

extern void av1_fn_0038131c(char *dst, const char *src);
extern void av1_fn_00380ef8(char *dst, const char *src);
extern void av1_fn_001c3050(char *dst, const char *dir, const char *file);
extern s32 av1_fn_002c43c0(void *files, const char *directory);
extern void *av1_fn_002874f8(const char *path);
extern void *av1_fn_002c4608(void *files, const char *path, s32 a2, s32 a3);
extern void av1_fn_002874b0(void *model, const char *path);
extern s32 av1_fn_0021ca78(s32 size, s32 align, s32 flags);
extern void av1_fn_00380e38(void *dst, s32 value, u32 size);
extern s32 av1_fn_00285138(const void *model, void *node, void *draw, s32 clear);
extern s32 av1_fn_002c2328(s32 kind, s32 a1);
extern s32 av1_fn_002db498(s32 node);
extern s32 av1_fn_002db750(s32 shadow);
extern void av1_fn_002c1858(void *timer, f32 value);
extern void av1_fn_002c4638(void *files, s32 node, const char *texture, const char *bones, s32 t0, const char *config, s32 t2);

#define NODE(self, i) ((Node *)PS2_PTR((self)->slots[i].node))
#define TEXT(p) ((const char *)PS2_PTR(p))

/* Loads the model of one form and puts it in its slot. */
void func_001C3138(Shifter *self, s32 index) {
    char directory[0x100];

    self->slots[index].loaded = 1;
    av1_fn_0038131c(directory, TEXT(av1_g_00444350[0]));
    av1_fn_002c43c0(av1_g_00444350, av1_g_00420b48);
    {
        char model_path[0x100] = {""};
        char texture_path[0x100] = {""};
        char bones_path[0x100] = {""};
        char config_path[0x100] = {""};
        char path[0x100];
        void *model;

        av1_fn_001c3050(model_path, TEXT(self->directory), TEXT(av1_g_0040aa68[index][FORM_MODEL]));
        av1_fn_001c3050(texture_path, TEXT(self->directory), TEXT(av1_g_0040aa68[index][FORM_TEXTURE]));
        av1_fn_001c3050(bones_path, TEXT(self->directory), TEXT(av1_g_0040aa68[index][FORM_BONES]));
        av1_fn_001c3050(config_path, TEXT(self->directory), TEXT(av1_g_0040aa68[index][FORM_CONFIG]));
        av1_fn_0038131c(path, model_path);
        av1_fn_00380ef8(path, av1_g_004221d8);
        model = av1_fn_002874f8(path);
        if (model == 0) {
            model = av1_fn_002c4608(av1_g_00444350, path, 0, 0);
            if (model == 0) {
                av1_fn_002c43c0(av1_g_00444350, directory);
                return;
            }
            av1_fn_002874b0(model, path);
        }
        self->slots[index].node = av1_fn_0021ca78(sizeof(Node), 0x10, 0);
        av1_fn_00380e38(NODE(self, index), 0, sizeof(Node));
        av1_fn_00285138(model, NODE(self, index), NODE(self, index)->draw, 0);
        NODE(self, index)->pair_1a8 = ((const Model *)model)->pair_00;
        NODE(self, index)->word_1c0 = NODE(self, index)->word_7c;
        NODE(self, index)->owner = self->owner;
        NODE(self, index)->self = self->slots[index].node;
        if (NODE(self, index)->word_0c != 0) {
            NODE(self, index)->lights = av1_fn_002c2328(7, NODE(self, index)->word_0c);
        } else {
            NODE(self, index)->lights = 0;
        }
        self->slots[index].shadow = av1_fn_002db498(self->slots[index].node);
        if (self->slots[index].shadow) av1_fn_002db750(self->slots[index].shadow);
        av1_fn_002c1858(NODE(self, index)->timer_a, 1.0f);
        av1_fn_002c1858(NODE(self, index)->timer_b, 1.0f);
        av1_fn_002c4638(av1_g_00444350, self->slots[index].node, texture_path, bones_path, 0xffff, config_path, 0xffff);
        av1_fn_002c43c0(av1_g_00444350, directory);
    }
}
