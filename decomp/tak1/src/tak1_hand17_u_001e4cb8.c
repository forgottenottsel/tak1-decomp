#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad000[0x168]; s32 skeleton; } Model;
typedef struct { u8 pad00[0xdc]; u8 is_on; } Light;
typedef struct { u8 pad00[0x30]; s32 item; } Hands;
typedef struct { u8 pad0000[0xa4]; s32 model; u8 pad00a8[0x3da0]; s32 hands; u8 pad3e4c[0x468]; u8 light; } Body;
typedef struct { s32 body; u8 pad004[0x1dc]; u8 is_moving; u8 is_off; } Mover;
typedef struct { s32 model; s32 body; s32 steps; s32 is_back; s32 flag; } Task; /* data of the task that moves it */
typedef struct { s32 data; } TaskHandle;

#define BODY(self) ((const Body *)PS2_PTR((self)->body))
#define TASK(handle) ((Task *)PS2_PTR(((const TaskHandle *)PS2_PTR(handle))->data))

extern s32 av1_fn_002dcdb8(s32 body, s32 index);
extern s32 av1_fn_00298c70(s32 skeleton, s32 id);
extern void av1_fn_00288b30(void *mover, s32 model, s32 bone, s32 a3, s32 t0, s32 t1);
extern s32 av1_fn_0021f688(void (*run)(void), s32 a1, s32 flags, s32 a3, s32 stack, s32 priority, s32 t2);
extern void av1_fn_001e4b20(void);
extern s32 av1_fn_002be8c8(s32 model, s32 layer);

typedef struct { u8 yes; } Answer;
static __inline__ Answer light_is_on(s32 light) {
    Answer on;
    on.yes = light && ((const Light *)PS2_PTR(light))->is_on;
    return on;
}
static __inline__ s32 start(Mover *self, s32 model, s32 bone) {
    av1_fn_00288b30(self, model, av1_fn_00298c70(((const Model *)PS2_PTR(model))->skeleton, bone), 4, 0, 0);
    return av1_fn_0021f688(av1_fn_001e4b20, 0, 0x1b000001, 1, 0x2000, 0x80, 0);
}
static __inline__ void task_init(s32 task, Mover *self, s32 model, s32 is_back) {
    TASK(task)->model = model;
    TASK(task)->body = self->body;
    TASK(task)->steps = 3;
    TASK(task)->is_back = is_back;
    TASK(task)->flag = PS2_ADDR(&self->is_moving);
}
/* Starts moving the held item to the other hand when the light or the animation calls for it. */
void func_001E4CB8(Mover *self) {
    u8 is_on;
    s32 light, model, task;
    if (self->is_moving) return;
    if (self->is_off) return;
    light = av1_fn_002dcdb8(self->body, BODY(self)->light);
    model = BODY(self)->model;
    is_on = light_is_on(light).yes;
    if (is_on == 1) {
        self->is_moving = 1;
        task = start(self, model, 0x3e8002d);
        if (task) task_init(task, self, model, 0);
        else self->is_moving = 0;
    } else if (((const Hands *)PS2_PTR(BODY(self)->hands))->item) {
        switch ((s16)av1_fn_002be8c8(model, 0)) {
        case 0x101:
        case 0x102:
        case 0x103:
        case 0x104:
        case 0x105:
        case 0x300:
        case 0x700:
            self->is_moving = 1;
            task = start(self, model, 0x3e8002c);
            if (task) task_init(task, self, model, 1);
            else self->is_moving = 0;
            break;
        }
    }
}
