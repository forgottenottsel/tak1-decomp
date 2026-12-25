#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define BYTE_UNIT (1.0f / 255.0f)

typedef struct { u8 r, g, b, a; } Color;
typedef struct { f32 u, v; } TexCoord;

/* settings of a trail as stored in the game data */
typedef struct {
    u8 pad0000[2];
    u8 life;      /* 0x02: 0..255 = 0..10 s */
    u8 spacing;   /* 0x03: 0..255 = 0..50 */
    u8 start_scale; /* 0x04 */
    u8 end_scale; /* 0x05 */
    u16 texture;  /* 0x06 */
    u8 pad0008[4];
    s32 flags;    /* 0x0c */
} TrailStyle;

typedef struct {
    u8 pad0000[0x28];
    s32 data;     /* 0x28 */
    s32 stride;   /* 0x2c */
    u8 pad0030[4];
    s32 texcoord; /* 0x34: offset in a vertex */
} VertexLayout;

typedef struct { s32 layout; } VertexBuffer;
typedef struct { s32 texcoord_sets; u8 pad0004[0x1c]; } VertexFormat;

typedef struct {
    s32 handle;       /* 0x00 */
    u8 pad0004[4];
    u16 flags;        /* 0x08 */
    u8 pad000a[2];
    s32 owner;        /* 0x0c */
    u8 pad0010[0x24];
    s32 points;       /* 0x34 */
    s32 point_count;  /* 0x38 */
    s32 used;         /* 0x3c */
    f32 life;         /* 0x40 */
    s32 mesh;         /* 0x44 */
    s32 vertices;     /* 0x48 */
    u8 pad004c[0x18];
    s32 style;        /* 0x64 */
    Color color;      /* 0x68 */
    f32 alpha;        /* 0x6c */
    f32 start_scale;  /* 0x70 */
    f32 end_scale;    /* 0x74 */
    s32 word_78;
    s32 word_7c;
    s32 word_80;
    f32 spacing;      /* 0x84 */
} Trail;

/* texture coordinates of the two edges, set up on first use */
extern f32 av1_gp_0042cd68[2];
extern s32 av1_gp_0042cd70;
extern f32 av1_gp_0042cd78[2];
extern s32 av1_gp_0042cd80;

extern void *av1_fn_002b43a0(void);
extern s32 av1_fn_0021ca78(s32 size, s32 align, s32 flags);
extern void *av1_fn_0021d158(s32 size);
extern s32 av1_fn_0025d278(void *vertices);
extern s32 av1_fn_00258298(void *mesh);
extern void *av1_fn_00380e38(void *dst, s32 value, u32 size);
extern void av1_fn_0025d2d8(void *vertices, s32 count, s32 a2, void *format);
extern void av1_fn_0025d340(void *vertices);
extern void av1_fn_0025d350(void *vertices);
extern u16 av1_fn_00254670(void);
extern void av1_fn_00258208(void *mesh, s32 a1);
extern void av1_fn_002583e0(void *mesh, s32 a1, s16 texture, s32 a3, s32 a4, s32 a5, s32 a6, s32 blend);
extern void av1_fn_002583b8(void *mesh, void *vertices);
extern void av1_fn_00258f30(void *mesh, void *indices, u16 count);
extern void av1_fn_0021d098(void *memory);
extern void av1_fn_002b7c70(s32 handle, s32 on);

static __inline__ const TexCoord *left_edge(void) {
    if (!av1_gp_0042cd70) {
        av1_gp_0042cd68[0] = 0.0f;
        av1_gp_0042cd68[1] = 0.0f;
        av1_gp_0042cd70 = 1;
    }
    return (const TexCoord *)av1_gp_0042cd68;
}

static __inline__ const TexCoord *right_edge(void) {
    if (!av1_gp_0042cd80) {
        av1_gp_0042cd78[0] = 1.0f;
        av1_gp_0042cd78[1] = 0.0f;
        av1_gp_0042cd80 = 1;
    }
    return (const TexCoord *)av1_gp_0042cd78;
}

static __inline__ void set_texcoord(VertexBuffer *vertices, s32 i, const TexCoord *value) {
    const VertexLayout *layout = (const VertexLayout *)PS2_PTR(vertices->layout);
    *(TexCoord *)PS2_PTR(layout->data + (layout->stride * i + layout->texcoord)) = *value;
}

/* Makes a trail. Life, spacing, texture and so on come from the style when there is one, else from the parameters.
 * Returns 0 when no more trails are free. */
void* func_002B64B8(const TrailStyle *style, s32 owner, s32 point_count, const Color *color, s32 additive,
                    f32 rate, f32 alpha, f32 life, f32 spacing) {
    Trail *self = (Trail *)av1_fn_002b43a0();
    VertexFormat format;
    s32 count, vertex_count, i;
    u16 texture;
    s16 *indices;

    if (self == 0) return 0;
    self->owner = owner;
    self->flags = 0;
    self->style = PS2_ADDR(style);
    if (color) self->color = *color;
    self->alpha = alpha * 255.0f;
    self->word_78 = 0;
    self->word_7c = 0;
    self->word_80 = 0;
    if (style) {
        self->life = (f32)style->life * (BYTE_UNIT * 10.0f);
    } else {
        self->life = life;
    }
    count = (s32)(rate * (self->life * 30.0f));
    if (point_count) count = point_count;
    if (rate == 1.0f) self->flags |= 0x100;
    if (style) {
        self->spacing = (f32)style->spacing * (BYTE_UNIT * 50.0f);
    } else {
        self->spacing = spacing;
    }
    if (style) additive = (style->flags >> 2) & 1;

    vertex_count = count * 2;
    self->points = av1_fn_0021ca78(count * 0x40, 0x10, 0);
    self->point_count = count;
    self->used = 0;
    self->vertices = av1_fn_0025d278(av1_fn_0021d158(4));
    self->mesh = av1_fn_00258298(av1_fn_0021d158(0x1c));
    av1_fn_00380e38(&format, 0, sizeof(format));
    format.texcoord_sets = 2;
    av1_fn_0025d2d8(PS2_PTR(self->vertices), vertex_count, 1, &format);
    av1_fn_0025d340(PS2_PTR(self->vertices));
    for (i = 0; i < vertex_count; i += 2) {
        const TexCoord *left = left_edge();
        const TexCoord *right = right_edge();
        set_texcoord((VertexBuffer *)PS2_PTR(self->vertices), i, left);
        set_texcoord((VertexBuffer *)PS2_PTR(self->vertices), i + 1, right);
    }
    av1_fn_0025d350(PS2_PTR(self->vertices));

    if (style) {
        texture = style->texture;
    } else {
        texture = av1_fn_00254670();
    }
    self->start_scale = 1.0f;
    self->end_scale = 1.0f;
    if (style) {
        self->start_scale = (f32)style->start_scale * BYTE_UNIT;
        self->end_scale = (f32)style->end_scale * BYTE_UNIT;
    }
    av1_fn_00258208(PS2_PTR(self->mesh), 0);
    av1_fn_002583e0(PS2_PTR(self->mesh), 0, (s16)texture, 3, 1, 1, 1, additive ? 8 : 1);
    av1_fn_002583b8(PS2_PTR(self->mesh), PS2_PTR(self->vertices));

    indices = (s16 *)PS2_PTR(av1_fn_0021ca78(vertex_count * 2, 0x10, 0));
    for (i = 0; i < vertex_count; i++) indices[i] = i;
    av1_fn_00258f30(PS2_PTR(self->mesh), indices, vertex_count);
    av1_fn_0021d098(indices);
    av1_fn_002b7c70(self->handle, 0);
    return self;
}
