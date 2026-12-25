#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_00214640(f64 x) __attribute__((const)); /* double to float */
extern void av1_fn_00252ed8(void *transform);
extern s32 av1_fn_00253cc0(void);
extern s32 av1_fn_00254738(s32 pool);
extern s32 av1_fn_0028c0d0(s32 a0);
extern s32 av1_fn_0028d600(s32 kind, s32 id, s32 a2);
extern s32 av1_fn_0028e020(void *model, s32 index);
extern s32 av1_fn_003811d0(const void *a, const void *b);   /* strcmp */
extern s32 av1_fn_00381438(const void *text);               /* strlen */
extern f64 av1_fn_00383178(const void *text);               /* atof */
extern s32 av1_fn_003831b8(const void *text);               /* atoi */
extern u8 av1_g_003e5af0[]; /* Keyword */

/* A word of the description, and what it sets. */
typedef struct {
    s32 name;
    s32 key;
} Keyword;
typedef struct { Keyword words[9]; } KeywordTable;

enum {
    KEY_NONE = -1,
    KEY_INSTANCE,
    KEY_TRANSFORM,
    KEY_U,
    KEY_U_SPEED,
    KEY_V,
    KEY_V_SPEED,
    KEY_ROTATION,
    KEY_ROTATION_SPEED
};

typedef struct {
    u16 count;
} __attribute__((packed)) Model;

typedef struct {
    u8 pad_00[0x18];
    f32 u, v, rotation, u_speed, v_speed, rotation_speed;
} TextureTransform;

typedef struct {
    u8 pad_00[0x90];
    s32 transform;      /* 0x90 */
} Instance;

#define KEYWORDS ((const KeywordTable *)(const void *)av1_g_003e5af0)

static __inline__ const char *text_next(const char *text) { return text + (av1_fn_00381438(text) + 1); }
static __inline__ f32 text_f32(const char *text) { return av1_fn_00214640(av1_fn_00383178(text)); }
static __inline__ TextureTransform *instance_transform(const Instance *instance) { return (TextureTransform *)PS2_PTR(instance->transform); }

/* Reads a list of words and values that says how the textures of a model's instances move. Returns whether it was understood. */
s32 func_0028F0B0(const char *description, s32 name) {
    Model *model = (Model *)PS2_PTR(av1_fn_0028d600(0x60, av1_fn_0028c0d0(name), 0));
    Instance *instance;
    const char *text;
    if (model == 0) return 0;
    text = description;
    instance = 0;
    while (*text != 0) {
        s32 i = 0;
        f32 value;
        TextureTransform *transform;
        while (KEYWORDS->words[i].key != KEY_NONE && av1_fn_003811d0(PS2_PTR(KEYWORDS->words[i].name), text) != 0) i++;
        text = text_next(text);
        if (instance == 0 && KEYWORDS->words[i].key != KEY_INSTANCE) return 0;
        switch (KEYWORDS->words[i].key) {
        case KEY_INSTANCE:
            i = av1_fn_003831b8(text);
            if (i < 0 || i >= model->count) return 0;
            instance = (Instance *)PS2_PTR(av1_fn_0028e020(model, i));
            break;
        case KEY_TRANSFORM:
            if (instance->transform == 0) {
                instance->transform = av1_fn_00254738(av1_fn_00253cc0());
                if (instance->transform == 0) return 0;
            }
            break;
        case KEY_U:
            value = text_f32(text);
            transform = instance_transform(instance);
            transform->u = value;
            av1_fn_00252ed8(transform);
            break;
        case KEY_U_SPEED:
            value = text_f32(text);
            transform = instance_transform(instance);
            transform->u_speed = value;
            av1_fn_00252ed8(transform);
            break;
        case KEY_V:
            value = text_f32(text);
            transform = instance_transform(instance);
            transform->v = value;
            av1_fn_00252ed8(transform);
            break;
        case KEY_V_SPEED:
            value = text_f32(text);
            transform = instance_transform(instance);
            transform->v_speed = value;
            av1_fn_00252ed8(transform);
            break;
        case KEY_ROTATION:
            value = text_f32(text);
            transform = instance_transform(instance);
            transform->rotation = value;
            av1_fn_00252ed8(transform);
            break;
        case KEY_ROTATION_SPEED:
            value = text_f32(text);
            transform = instance_transform(instance);
            transform->rotation_speed = value;
            av1_fn_00252ed8(transform);
            break;
        }
        text = text_next(text);
    }
    return 1;
}
