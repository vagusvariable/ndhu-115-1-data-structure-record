// sentinel node, list has head with no value
#ifndef __ONLY_LIST_H__
#define __ONLY_LIST_H__

typedef struct list_head {
    struct list_head * next;
    struct list_head * prev;
} list_t;

void init_list(list_t * head);
int list_is_empty(list_t *head);
void list_add(list_t * new_list, list_t * head);
void list_add_tail(list_t * new_list, list_t * head);
void list_del(list_t * entry);

#endif