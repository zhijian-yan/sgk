// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#include "sgk_widget.h"
#include "draw/sgk_common.h"
#include "sgk_core.h"
#include "sgk_list.h"

#define sgk_widget_walk_to_root(widget, parent) \
    for (parent = widget->parent; parent; parent = parent->parent)

void sgk_widget_init(sgk_widget_t *widget, sgk_widget_class_t *cls, sgk_int_t x,
                     sgk_int_t y, sgk_int_t w, sgk_int_t h, void *user_data) {
    memset(widget, 0, sizeof(sgk_widget_t));
    sgk_init_list_head(&widget->sibling);
    sgk_init_list_head(&widget->children);
    sgk_normalize_rect(&x, &y, &w, &h);
    sgk_set_rect(&widget->rect, x, y, w, h);
    widget->cls = cls;
    widget->user_data = user_data;
}

void sgk_widget_class_config(sgk_widget_class_t *cls, sgk_widget_draw_t draw) {
    cls->draw = draw;
}

int sgk_widget_add(sgk_widget_t *widget, sgk_widget_t *parent) {
    if (!sgk_list_empty(&widget->sibling) || widget == parent)
        return -1;
    widget->parent = parent;
    sgk_list_add_tail(&widget->sibling, &parent->children);
    return 0;
}

int sgk_widget_remove(sgk_widget_t *widget) {
    if (sgk_list_empty(&widget->sibling))
        return -1;
    sgk_list_del(&widget->sibling);
    widget->parent = NULL;
    return 0;
}

void sgk_widget_get_origin_coords(sgk_widget_t *widget, sgk_int_t *ox,
                                  sgk_int_t *oy) {
    sgk_widget_t *parent;
    sgk_int_t x = widget->rect.x;
    sgk_int_t y = widget->rect.y;
    sgk_widget_walk_to_root(widget, parent) {
        x += parent->rect.x;
        y += parent->rect.y;
    }
    *ox = x;
    *oy = y;
}

int sgk_widget_get_bounds(sgk_widget_t *widget, sgk_area_t *bounds) {
    sgk_widget_get_origin_coords(widget, &bounds->left, &bounds->top);
    bounds->right = bounds->left + widget->rect.w - 1;
    bounds->bottom = bounds->top + widget->rect.h - 1;
    if (bounds->left > bounds->right || bounds->top > bounds->bottom)
        return -1;
    return 0;
}

void sgk_widget_set_coords(sgk_display_t *disp, sgk_widget_t *widget,
                           sgk_int_t x, sgk_int_t y) {
    sgk_invalidate_widget(disp, widget);
    widget->rect.x = x;
    widget->rect.y = y;
    sgk_invalidate_widget(disp, widget);
}

void sgk_widget_set_size(sgk_display_t *disp, sgk_widget_t *widget, sgk_int_t w,
                         sgk_int_t h) {
    sgk_invalidate_widget(disp, widget);
    if (w < 0)
        w = -w;
    if (h < 0)
        h = -h;
    widget->rect.w = w;
    widget->rect.h = h;
    sgk_invalidate_widget(disp, widget);
}

void sgk_widget_set_rect(sgk_display_t *disp, sgk_widget_t *widget, sgk_int_t x,
                         sgk_int_t y, sgk_int_t w, sgk_int_t h) {
    sgk_normalize_rect(&x, &y, &w, &h);
    sgk_invalidate_widget(disp, widget);
    sgk_set_rect(&widget->rect, x, y, w, h);
    sgk_invalidate_widget(disp, widget);
}
