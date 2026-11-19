// sentinel node, list has head with no value
#ifndef __LIST_H__
#define __LIST_H__

typedef struct list_head {
    struct list_head * next;
    struct list_head * prev;
} list_t;

static inline void __list_add(list_t * new_list, list_t * prev, list_t * next) {
    next->prev = new_list;
    new_list->next = next;
    new_list->prev = prev;
    prev->next = new_list;
}

static inline void __list_del(list_t * prev, list_t * next) {
    next->prev = prev;
    prev->next = next;
}

static inline void init_list(list_t * head) {
    head->next = head;
    head->prev = head;
}

static inline int list_is_empty(list_t *head) {
    return head->next == head;
}

// head new_list head->next
static inline void list_add(list_t * new_list, list_t * head) {
    __list_add(new_list, head, head->next);
}

// head->prev(tail) new_list head
static inline void list_add_tail(list_t * new_list, list_t * head) {
    __list_add(new_list, head->prev, head);
}

static inline void list_del(list_t * entry) {
    __list_del(entry->prev, entry->next);
    entry->next = entry;
    entry->prev = entry;
}

#endif