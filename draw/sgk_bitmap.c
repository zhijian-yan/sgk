// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#include "sgk_bitmap.h"
#include "sgk_common.h"

void sgk_draw_bitmap_1bpp(sgk_display_t *disp, sgk_int_t x, sgk_int_t y,
                          sgk_int_t w, sgk_int_t h, const uint8_t *bitmap,
                          sgk_color_t color) {
    sgk_normalize_rect(&x, &y, &w, &h);
    sgk_logical_offset(x, y);
    sgk_rect_t bmp = {x, y, w, h};
    if (sgk_clip_rect(&disp->clip_area, &x, &y, &w, &h))
        return;
    sgk_int_t dx = x - bmp.x;
    sgk_int_t dy = y - bmp.y;
    sgk_buffer_offset(x, y);
    for (sgk_int_t i = 0; i < h; ++i) {
        size_t index = dx + ((dy + i) >> 3) * (size_t)bmp.w;
        sgk_int_t mask = 1U << ((dy + i) & 7);
        sgk_int_t temp = y + i;
        for (sgk_int_t j = 0; j < w; ++j) {
            if (bitmap[index + j] & mask)
                disp->write_pixel(&disp->fb, x + j, temp, color);
        }
    }
}

void sgk_draw_bitmap(sgk_display_t *disp, sgk_int_t x, sgk_int_t y, sgk_int_t w,
                     sgk_int_t h, const uint8_t *bitmap) {
    sgk_normalize_rect(&x, &y, &w, &h);
    sgk_logical_offset(x, y);
    sgk_rect_t bmp = {x, y, w, h};
    if (sgk_clip_rect(&disp->clip_area, &x, &y, &w, &h))
        return;
    sgk_framebuffer_t *fb = &disp->fb;
    size_t pixel_size = fb->pixel_size;
    size_t copy_size = w * pixel_size;
    size_t src_stride = bmp.w * pixel_size;
    size_t des_stride = fb->slice_width * pixel_size;
    const uint8_t *src =
        bitmap + ((x - bmp.x) + (y - bmp.y) * (size_t)bmp.w) * pixel_size;
    sgk_buffer_offset(x, y);
    uint8_t *des = (uint8_t *)disp->fb.buffer +
                   (x + (y >> fb->pixel_shift) * fb->slice_width) * pixel_size;
    for (sgk_int_t i = 0; i < h; ++i) {
        memcpy(des, src, copy_size);
        src += src_stride;
        des += des_stride;
    }
}
