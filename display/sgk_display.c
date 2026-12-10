// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#include "sgk_display.h"
#include "core/sgk_core.h"
#include "draw/sgk_common.h"
#include "sgk_pixel.h"

static int sgk_set_pixel_format(sgk_display_t *disp, size_t buffer_size,
                                sgk_pixel_format_t pixel_format);

int sgk_display_init(sgk_display_t *disp, const sgk_display_config_t *config) {
    if (!config->framebuffer || !config->buffer_size)
        return -1;
    if (!config->hor_res || !config->ver_res)
        return -1;
    if (!config->dirty_areas || !config->dirty_pending_areas ||
        !config->dirty_cap)
        return -1;
    memset(disp, 0, sizeof(sgk_display_t));
    disp->fb.buffer = config->framebuffer;
    disp->dirty.dirty_areas = config->dirty_areas;
    disp->dirty.dirty_pending_areas = config->dirty_pending_areas;
    disp->dirty.dirty_cap = config->dirty_cap;
    disp->frame_start = config->frame_start;
    disp->frame_end = config->frame_end;
    disp->user_data = config->user_data;
    disp->anim_head.next = &disp->anim_head;
    disp->anim_head.prev = &disp->anim_head;
    sgk_widget_init(&disp->root, &disp->background, 0, 0, config->hor_res,
                    config->ver_res, NULL);
    if (sgk_set_pixel_format(disp, config->buffer_size, config->pixel_format))
        return -1;
    sgk_set_invalidate_full_screen(disp, config->flag_invalidate_full_screen);
    sgk_invalidate_area(disp, 0, 0, config->hor_res - 1, config->ver_res - 1);
    return 0;
}

static int sgk_set_pixel_format(sgk_display_t *disp, size_t buffer_size,
                                sgk_pixel_format_t pixel_format) {
    size_t pixel_num;
    size_t pixel_size = 1;
    sgk_int_t pixel_shift = 0;
    switch (pixel_format) {
        case SGK_PIXEL_FORMAT_1BIT:
            pixel_size = 1;
            pixel_shift = 3;
            disp->write_pixel = sgk_write_pixel_1bpp;
            disp->write_pixel_hline = sgk_write_pixel_hline_1bpp;
            break;
        case SGK_PIXEL_FORMAT_8BIT:
            pixel_size = 1;
            pixel_shift = 0;
            disp->write_pixel = sgk_write_pixel_8bpp;
            disp->write_pixel_hline = sgk_write_pixel_hline_8bpp;
            break;
        case SGK_PIXEL_FORMAT_16BIT:
            pixel_size = 2;
            pixel_shift = 0;
            disp->write_pixel = sgk_write_pixel_16bpp;
            disp->write_pixel_hline = sgk_write_pixel_hline_16bpp;
            break;
        case SGK_PIXEL_FORMAT_24BIT:
            pixel_size = 3;
            pixel_shift = 0;
            disp->write_pixel = sgk_write_pixel_24bpp;
            disp->write_pixel_hline = sgk_write_pixel_hline_24bpp;
            break;
        case SGK_PIXEL_FORMAT_32BIT:
            pixel_size = 4;
            pixel_shift = 0;
            disp->write_pixel = sgk_write_pixel_32bpp;
            disp->write_pixel_hline = sgk_write_pixel_hline_32bpp;
            break;
        default:
            return -1;
    }
    pixel_num = buffer_size / pixel_size;
    if (pixel_num < disp->root.rect.w)
        return -1;
    disp->fb.pixel_num = pixel_num;
    disp->fb.pixel_size = pixel_size;
    disp->fb.pixel_shift = pixel_shift;
    disp->fb.buffer_size = pixel_num * pixel_size;
    return 0;
}

void sgk_clear_framebuffer(sgk_display_t *disp, uint8_t value) {
    memset(disp->fb.buffer, value, disp->fb.buffer_size);
}

void sgk_clear_rect(sgk_display_t *disp, sgk_int_t x, sgk_int_t y, sgk_int_t w,
                    sgk_int_t h, uint8_t value) {
    sgk_normalize_rect(&x, &y, &w, &h);
    sgk_logical_offset(x, y);
    if (sgk_clip_rect(&disp->clip_area, &x, &y, &w, &h))
        return;
    sgk_buffer_offset(x, y);
    sgk_framebuffer_t *fb = &disp->fb;
    if (fb->pixel_shift) {
        sgk_write_rect(disp, x, y, w, h, value);
    } else {
        size_t rect_width_size = w * fb->pixel_size;
        size_t slice_width_size = fb->slice_width * fb->pixel_size;
        uint8_t *src = (uint8_t *)fb->buffer;
        src += x * fb->pixel_size + y * slice_width_size;
        for (sgk_int_t i = 0; i < h; ++i) {
            memset(src, value, rect_width_size);
            src += slice_width_size;
        }
    }
}

void sgk_clear_widget(sgk_display_t *disp, const sgk_widget_t *widget,
                      uint8_t value) {
    sgk_clear_rect(disp, 0, 0, widget->rect.w, widget->rect.h, value);
}

void sgk_set_framebuffer(sgk_display_t *disp, void *buffer) {
    disp->fb.buffer = buffer;
}

uint16_t sgk_get_frame_count(sgk_display_t *disp) {
    return disp->frame_count;
}

void sgk_reset_frame_count(sgk_display_t *disp) {
    disp->frame_count = 0;
}
