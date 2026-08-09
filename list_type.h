#pragma once

typedef struct list_item_ {
    struct list_item_ * next, *prev;
} list_item_t;

void * list_next(void * list_item);
void * list_erase(void * list_item);
void * list_add(void *list_item, void * list_to_attach);
