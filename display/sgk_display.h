// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#ifndef SGK_DISPLAY_H
#define SGK_DISPLAY_H

#include "core/sgk_types.h"
#include "core/sgk_widget.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    SGK_PIXEL_FORMAT_1BIT,
    SGK_PIXEL_FORMAT_8BIT,
    SGK_PIXEL_FORMAT_16BIT,
    SGK_PIXEL_FORMAT_24BIT,
    SGK_PIXEL_FORMAT_32BIT,
} sgk_pixel_format_t;

typedef struct {
    void *framebuffer;
    size_t buffer_size;
    size_t hor_res;
    size_t ver_res;
    void *dirty_areas;
    void *dirty_pending_areas;
    uint8_t dirty_cap;
    uint8_t flag_invalidate_full_screen;
    sgk_pixel_format_t pixel_format;
    void (*frame_start)(void *user_data);
    void (*frame_end)(void *user_data);
    void *user_data;
} sgk_display_config_t;

typedef struct {
    void *buffer;
    size_t buffer_size;
    size_t slice_width;
    size_t pixel_num;
    size_t pixel_size;
    sgk_int_t pixel_shift;
} sgk_framebuffer_t;

typedef struct {
    sgk_area_t slice_area;
    sgk_rect_t slice_rect;
    sgk_int_t slice_height;
    uint8_t slice_state;
} sgk_slice_t;

typedef struct {
    sgk_area_t *dirty_areas;
    sgk_area_t *dirty_pending_areas;
    uint8_t dirty_cap;
    volatile uint8_t dirty_count;
    uint8_t pending_count;
    uint8_t state;
    volatile uint8_t flag_full;
} sgk_dirty_t;

typedef void (*sgk_write_pixel_t)(sgk_framebuffer_t *fb, sgk_int_t x,
                                  sgk_int_t y, sgk_color_t format_color);

typedef void (*sgk_write_pixel_hline_t)(sgk_framebuffer_t *fb, sgk_int_t x,
                                        sgk_int_t y, sgk_int_t len,
                                        sgk_color_t format_color);

struct sgk_display {
    sgk_framebuffer_t fb;
    sgk_slice_t slice;
    sgk_dirty_t dirty;
    sgk_int_t logical_x;
    sgk_int_t logical_y;
    sgk_int_t buffer_x;
    sgk_int_t buffer_y;
    uint16_t frame_count;
    sgk_area_t clip_area;
    sgk_area_t widget_bounds;
    sgk_widget_t root;
    sgk_widget_class_t background;
    struct sgk_list_head anim_head;
    sgk_write_pixel_t write_pixel;
    sgk_write_pixel_hline_t write_pixel_hline;
    void (*frame_start)(void *user_data);
    void (*frame_end)(void *user_data);
    void *user_data;
};

int sgk_display_init(sgk_display_t *disp, const sgk_display_config_t *config);
void sgk_clear_framebuffer(sgk_display_t *disp, uint8_t value);
void sgk_clear_rect(sgk_display_t *disp, sgk_int_t x, sgk_int_t y, sgk_int_t w,
                    sgk_int_t h, uint8_t value);
void sgk_clear_widget(sgk_display_t *disp, const sgk_widget_t *widget,
                      uint8_t value);
void sgk_set_framebuffer(sgk_display_t *disp, void *buffer);
uint16_t sgk_get_frame_count(sgk_display_t *disp);
void sgk_reset_frame_count(sgk_display_t *disp);

#ifdef __cplusplus
}
#endif

#endif
