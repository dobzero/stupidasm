#include "list_type.h"


void * list_next(void * list_item) {
    void *next_ptr=((list_item_t*)list_item)->next;
    return next_ptr; // next
}
void * list_erase(void * list_item) {
    list_item_t *prev=((list_item_t*)list_item)->prev;
    list_item_t *next=list_next(list_item);
    if (next)
        next->prev=prev;
    if (prev)
        prev->next=next;
    return next; // next it in the list or null
}
void * list_add(void *list_item, void * list_to_attach) {
    list_item_t *p=list_item;
    for (; p->next; p = p->next) {}
    p->next = list_to_attach;
    ((list_item_t*)list_to_attach)->prev = p;
    return p; // where the new item has placed
}