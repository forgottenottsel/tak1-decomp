#include "ps2_types.h"

typedef struct Node_2e6eb0 {
    u8 pad0[0x2c];
    struct Node_2e6eb0 *prev[2];
    struct Node_2e6eb0 *next[2];
} Node_2e6eb0;

typedef struct {
    u8 pad0[0x14];
    Node_2e6eb0 *head[2];
    Node_2e6eb0 *tail[2];
} List_2e6eb0;

void func_002E6EB0(List_2e6eb0 *l, Node_2e6eb0 *n) {
    u32 i;
    for (i = 0; i < 2; i++) {
        if (l->head[i] == n) {
            l->head[i] = n->next[i];
        } else {
            n->prev[i]->next[i] = n->next[i];
        }
        if (l->tail[i] == n) {
            l->tail[i] = n->prev[i];
        } else {
            n->next[i]->prev[i] = n->prev[i];
        }
        n->prev[i] = 0;
        n->next[i] = 0;
    }
}
