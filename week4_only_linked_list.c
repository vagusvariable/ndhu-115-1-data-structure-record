#include <stdio.h>
#include <stdlib.h>
#include "week4_only_linked_list.h"

static void __list_add(list_t * new_list, list_t * prev, list_t * next) {
    next->prev = new_list;
    new_list->next = next;
    new_list->prev = prev;
    prev->next = new_list;
}

static void __list_del(list_t * prev, list_t * next) {
    next->prev = prev;
    prev->next = next;
}

void init_list(list_t * head) {
    head->next = head;
    head->prev = head;
}

int list_is_empty(list_t *head) {
    return head->next == head;
}

// head new_list head->next
void list_add(list_t * new_list, list_t * head) {
    __list_add(new_list, head, head->next);
}

// head->prev(tail) new_list head
void list_add_tail(list_t * new_list, list_t * head) {
    __list_add(new_list, head->prev, head);
}

void list_del(list_t * entry) {
    __list_del(entry->prev, entry->next);
    // 分離
    entry->next = entry;
    entry->prev = entry;
}