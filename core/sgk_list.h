// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#ifndef SGK_LIST_H
#define SGK_LIST_H

#include "sgk_types.h"
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define sgk_container_of(ptr, type, member) \
    ((type *)((char *)(ptr) - offsetof(type, member)))

#define SGK_LIST_HEAD_INIT(name) {&(name), &(name)}
#define SGK_LIST_HEAD(name)      struct sgk_list_head name = SGK_LIST_HEAD_INIT(name)

static inline void sgk_init_list_head(struct sgk_list_head *list) {
    list->next = list;
    list->prev = list;
}

static inline void sgk_list_add_internal(struct sgk_list_head *node,
                                         struct sgk_list_head *prev,
                                         struct sgk_list_head *next) {
    next->prev = node;
    node->next = next;
    node->prev = prev;
    prev->next = node;
}

static inline void sgk_list_add(struct sgk_list_head *node,
                                struct sgk_list_head *head) {
    sgk_list_add_internal(node, head, head->next);
}

static inline void sgk_list_add_tail(struct sgk_list_head *node,
                                     struct sgk_list_head *head) {
    sgk_list_add_internal(node, head->prev, head);
}

static inline void sgk_list_del_internal(struct sgk_list_head *prev,
                                         struct sgk_list_head *next) {
    next->prev = prev;
    prev->next = next;
}

static inline void sgk_list_del(struct sgk_list_head *entry) {
    sgk_list_del_internal(entry->prev, entry->next);
    entry->next = entry;
    entry->prev = entry;
}

static inline int sgk_list_is_first(const struct sgk_list_head *list,
                                    const struct sgk_list_head *head) {
    return list->prev == head;
}

static inline int sgk_list_is_last(const struct sgk_list_head *list,
                                   const struct sgk_list_head *head) {
    return list->next == head;
}

static inline int sgk_list_is_head(const struct sgk_list_head *list,
                                   const struct sgk_list_head *head) {
    return list == head;
}

static inline int sgk_list_empty(const struct sgk_list_head *head) {
    return head->next == head;
}

#define sgk_list_entry(ptr, type, member) sgk_container_of(ptr, type, member)

#define sgk_list_first_entry(ptr, type, member) \
    sgk_list_entry((ptr)->next, type, member)

#define sgk_list_last_entry(ptr, type, member) \
    sgk_list_entry((ptr)->prev, type, member)

#define sgk_list_next_entry(pos, type, member) \
    sgk_list_entry((pos)->member.next, type, member)

#define sgk_list_prev_entry(pos, type, member) \
    sgk_list_entry((pos)->member.prev, type, member)

#define sgk_list_for_each(pos, head) \
    for (pos = (head)->next; !sgk_list_is_head(pos, (head)); pos = pos->next)

#define sgk_list_for_each_safe(pos, n, head)                                \
    for (pos = (head)->next, n = pos->next; !sgk_list_is_head(pos, (head)); \
         pos = n, n = pos->next)

#define sgk_list_entry_is_head(pos, head, member) \
    sgk_list_is_head(&pos->member, (head))

#define sgk_list_for_each_entry(pos, type, head, member) \
    for (pos = sgk_list_first_entry(head, type, member); \
         !sgk_list_entry_is_head(pos, head, member);     \
         pos = sgk_list_next_entry(pos, type, member))

#ifdef __cplusplus
}
#endif

#endif
