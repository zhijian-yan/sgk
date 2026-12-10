// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#include "sgk_core.h"
#include "draw/sgk_common.h"
#include "sgk_animation.h"
#include "sgk_list.h"
#include "sgk_port.h"

#define SGK_STATE_SLICE_PREPARE  0
#define SGK_STATE_SLICE_RUNNING  1
#define SGK_STATE_DIRTY_IDLE     0
#define SGK_STATE_DIRTY_FLUSHING 1

static inline void sgk_area_get_intersect(sgk_area_t *area, sgk_int_t left,
                                          sgk_int_t top, sgk_int_t right,
                                          sgk_int_t bottom) {
    if (area->left < left)
        area->left = left;
    if (area->top < top)
        area->top = top;
    if (area->right > right)
        area->right = right;
    if (area->bottom > bottom)
        area->bottom = bottom;
}

static inline void sgk_area_get_union(sgk_area_t *area, sgk_int_t left,
                                      sgk_int_t top, sgk_int_t right,
                                      sgk_int_t bottom) {
    if (area->left > left)
        area->left = left;
    if (area->top > top)
        area->top = top;
    if (area->right < right)
        area->right = right;
    if (area->bottom < bottom)
        area->bottom = bottom;
}

static inline int sgk_area_set_intersect(sgk_area_t *area, sgk_int_t left,
                                         sgk_int_t top, sgk_int_t right,
                                         sgk_int_t bottom) {
    if (!sgk_area_intersects(area, left, top, right, bottom))
        return 0;
    sgk_area_get_intersect(area, left, top, right, bottom);
    return 1;
}

static inline int sgk_area_set_union(sgk_area_t *area, sgk_int_t left,
                                     sgk_int_t top, sgk_int_t right,
                                     sgk_int_t bottom) {
    if (!sgk_area_intersects(area, left, top, right, bottom))
        return 0;
    sgk_area_get_union(area, left, top, right, bottom);
    return 1;
}

static void sgk_merge_dirty(sgk_dirty_t *dirty) {
    sgk_area_t *areas = dirty->dirty_pending_areas;
    uint8_t count = dirty->pending_count;
    uint8_t merged = 0;
    for (uint8_t i = 0; i < count; ++i) {
        sgk_area_t area = areas[i];
        uint8_t j = 0;
        while (j < merged) {
            if (!sgk_area_set_union(&areas[j], area.left, area.top, area.right,
                                    area.bottom)) {
                ++j;
                continue;
            }
            area = areas[j];
            --merged;
            areas[j] = areas[merged];
            j = 0;
        }
        areas[merged] = area;
        ++merged;
    }
    dirty->pending_count = merged;
}

static inline void sgk_dirty_page_align(sgk_area_t *area,
                                        sgk_int_t pixel_shift) {
    if (pixel_shift) {
        sgk_int_t mask = (1U << pixel_shift) - 1U;
        area->top &= ~mask;
        area->bottom |= mask;
    }
}

static void sgk_invalidate_root(sgk_display_t *disp) {
    sgk_rect_t *root_rect = &disp->root.rect;
    sgk_set_area(&disp->dirty.dirty_areas[0], root_rect->x, root_rect->y,
                 root_rect->x + root_rect->w - 1,
                 root_rect->y + root_rect->h - 1);
    sgk_dirty_page_align(&disp->dirty.dirty_areas[0], disp->fb.pixel_shift);
    disp->dirty.dirty_count = 1;
}

void sgk_invalidate_area(sgk_display_t *disp, sgk_int_t left, sgk_int_t top,
                         sgk_int_t right, sgk_int_t bottom) {
    sgk_dirty_t *dirty = &disp->dirty;
    sgk_area_t area;
    sgk_rect2area(&disp->root.rect, &area);
    if (!sgk_area_set_intersect(&area, left, top, right, bottom))
        return;
    sgk_dirty_page_align(&area, disp->fb.pixel_shift);
    int lock_state = sgk_lock();
    if (dirty->dirty_count == dirty->dirty_cap)
        dirty->flag_full = 1;
    if (dirty->flag_full) {
        dirty->dirty_count = 1;
        sgk_unlock(lock_state);
        return;
    }
    sgk_set_area(&dirty->dirty_areas[dirty->dirty_count], area.left, area.top,
                 area.right, area.bottom);
    dirty->dirty_count += 1;
    sgk_unlock(lock_state);
}

int sgk_invalidate_widget(sgk_display_t *disp, sgk_widget_t *widget) {
    if (!widget)
        return -1;
    sgk_area_t area = {0};
    if (sgk_widget_get_bounds(widget, &area))
        return -1;
    sgk_invalidate_area(disp, area.left, area.top, area.right, area.bottom);
    return 0;
}

void sgk_invalidate_display(sgk_display_t *disp) {
    sgk_invalidate_root(disp);
}

static int sgk_slice(sgk_display_t *disp, sgk_area_t *dirty_area) {
    sgk_slice_t *slice = &disp->slice;
    if (slice->slice_state == SGK_STATE_SLICE_PREPARE) {
        sgk_area2rect(dirty_area, &slice->slice_rect);
        slice->slice_height = 0;
        slice->slice_state = SGK_STATE_SLICE_RUNNING;
    }
    if (slice->slice_state == SGK_STATE_SLICE_RUNNING) {
        sgk_int_t slice_w, slice_h;
        disp->buffer_x = slice->slice_rect.x;
        disp->buffer_y = slice->slice_rect.y + slice->slice_height;
        slice_w = slice->slice_rect.w;
        size_t slice_num = (disp->fb.pixel_num / slice->slice_rect.w)
                           << disp->fb.pixel_shift;
        sgk_int_t slice_need = slice->slice_rect.h - slice->slice_height;
        slice_h = (slice_need <= slice_num) ? slice_need : (sgk_int_t)slice_num;
        disp->fb.slice_width = slice_w;
        slice->slice_height += slice_h;
        sgk_set_area(&slice->slice_area, disp->buffer_x, disp->buffer_y,
                     disp->buffer_x + slice_w - 1,
                     disp->buffer_y + slice_h - 1);
        if (slice->slice_height == slice->slice_rect.h) {
            slice->slice_state = SGK_STATE_SLICE_PREPARE;
            return 1;
        }
    }
    return 0;
}

static void sgk_animation_process(sgk_display_t *disp, uint16_t elapsed) {
    struct sgk_list_head *pos;
    struct sgk_list_head *next;
    sgk_list_for_each_safe(pos, next, &disp->anim_head) {
        sgk_animation_t *anim = sgk_list_entry(pos, sgk_animation_t, node);
        sgk_animation_apply(disp, anim, elapsed);
    }
}

static void sgk_draw_process(sgk_display_t *disp, sgk_widget_t *widget,
                             sgk_int_t ox, sgk_int_t oy,
                             const sgk_area_t *parent_bounds) {
    sgk_area_t bounds = *parent_bounds;
    if (!sgk_area_set_intersect(&bounds, ox, oy, ox + widget->rect.w - 1,
                                oy + widget->rect.h - 1))
        return;
    disp->logical_x = ox;
    disp->logical_y = oy;
    disp->widget_bounds = bounds;
    disp->clip_area = bounds;
    if (widget->cls->draw)
        widget->cls->draw(disp, widget);
    sgk_widget_t *child;
    sgk_list_for_each_entry(child, sgk_widget_t, &widget->children, sibling) {
        sgk_draw_process(disp, child, ox + child->rect.x, oy + child->rect.y,
                         &bounds);
    }
}

static int sgk_draw_dirty(sgk_display_t *disp, sgk_widget_t *invalidate_widget,
                          sgk_area_t *dirty_area, sgk_area_t *flush_area) {
    int ret = sgk_slice(disp, dirty_area);
    if (flush_area)
        *flush_area = disp->slice.slice_area;
    sgk_int_t ox, oy;
    sgk_widget_get_origin_coords(invalidate_widget, &ox, &oy);
    sgk_draw_process(disp, invalidate_widget, ox, oy, &disp->slice.slice_area);
    return ret;
}

int sgk_draw(sgk_display_t *disp, sgk_area_t *flush_area, uint16_t elapsed) {
    sgk_dirty_t *dirty = &disp->dirty;
    if (dirty->state == SGK_STATE_DIRTY_IDLE) {
        sgk_animation_process(disp, elapsed);
        if (dirty->dirty_count) {
            int lock_state = sgk_lock();
            // full refresh
            if (dirty->flag_full)
                sgk_invalidate_root(disp);
            // switch buffer
            sgk_area_t *temp = dirty->dirty_areas;
            dirty->dirty_areas = dirty->dirty_pending_areas;
            dirty->dirty_pending_areas = temp;
            dirty->pending_count = dirty->dirty_count;
            // reset dirty
            dirty->dirty_count = 0;
            dirty->flag_full = 0;
            sgk_unlock(lock_state);
            // merge dirty
            sgk_merge_dirty(dirty);
            // switch state
            dirty->state = SGK_STATE_DIRTY_FLUSHING;
            // a frame start
            if (disp->frame_start)
                disp->frame_start(disp->user_data);
        }
    }
    if (dirty->state == SGK_STATE_DIRTY_FLUSHING) {
        if (sgk_draw_dirty(
                disp, &disp->root,
                &disp->dirty.dirty_pending_areas[dirty->pending_count - 1],
                flush_area)) {
            dirty->pending_count -= 1;
        }
        // a frame end
        if (dirty->pending_count == 0) {
            disp->frame_count += 1;
            if (disp->frame_end)
                disp->frame_end(disp->user_data);
            // switch state
            dirty->state = SGK_STATE_DIRTY_IDLE;
        }
        return 1;
    }
    return 0;
}

int sgk_set_clip_area(sgk_display_t *disp, sgk_int_t left, sgk_int_t top,
                      sgk_int_t right, sgk_int_t bottom) {
    disp->clip_area = disp->widget_bounds;
    return sgk_area_set_intersect(&disp->clip_area, left, top, right, bottom);
}

void sgk_restore_clip_area(sgk_display_t *disp) {
    disp->clip_area = disp->widget_bounds;
}

void sgk_set_invalidate_full_screen(sgk_display_t *disp, uint8_t enable) {
    disp->dirty.flag_full = enable;
}
