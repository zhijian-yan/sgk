// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#ifndef SGK_WIDGET_H
#define SGK_WIDGET_H

#include "sgk_types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*sgk_widget_draw_t)(sgk_display_t *disp, sgk_widget_t *widget);

typedef struct {
    sgk_widget_draw_t draw;
} sgk_widget_class_t;

struct sgk_widget {
    sgk_widget_class_t *cls;
    sgk_widget_t *parent;
    struct sgk_list_head sibling;
    struct sgk_list_head children;
    sgk_rect_t rect;
    void *user_data;
    uint16_t flags;
};

void sgk_widget_init(sgk_widget_t *widget, sgk_widget_class_t *cls, sgk_int_t x,
                     sgk_int_t y, sgk_int_t w, sgk_int_t h, void *user_data);
void sgk_widget_class_config(sgk_widget_class_t *cls, sgk_widget_draw_t draw);
int sgk_widget_add(sgk_widget_t *widget, sgk_widget_t *parent);
int sgk_widget_remove(sgk_widget_t *widget);
void sgk_widget_get_origin_coords(sgk_widget_t *widget, sgk_int_t *ox,
                                  sgk_int_t *oy);
int sgk_widget_get_bounds(sgk_widget_t *widget, sgk_area_t *bounds);
void sgk_widget_set_coords(sgk_display_t *disp, sgk_widget_t *widget,
                           sgk_int_t x, sgk_int_t y);
void sgk_widget_set_size(sgk_display_t *disp, sgk_widget_t *widget, sgk_int_t w,
                         sgk_int_t h);
void sgk_widget_set_rect(sgk_display_t *disp, sgk_widget_t *widget, sgk_int_t x,
                         sgk_int_t y, sgk_int_t w, sgk_int_t h);

#ifdef __cplusplus
}
#endif

#endif
