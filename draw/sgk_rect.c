// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#include "sgk_rect.h"
#include "sgk_common.h"
#include "sgk_line.h"

void sgk_draw_circle_section(sgk_display_t *disp, sgk_int_t xc, sgk_int_t yc,
                             sgk_int_t r, sgk_int_t offset_x,
                             sgk_int_t offset_y, sgk_color_t color);
void sgk_draw_filled_circle_section(sgk_display_t *disp, sgk_int_t xc,
                                    sgk_int_t yc, sgk_int_t r,
                                    sgk_int_t offset_x, sgk_int_t offset_y,
                                    sgk_color_t color);

void sgk_draw_rect(sgk_display_t *disp, sgk_int_t x, sgk_int_t y, sgk_int_t w,
                   sgk_int_t h, int is_filled, sgk_color_t color) {
    sgk_normalize_rect(&x, &y, &w, &h);
    if (is_filled != 0 || h < 2 || w < 2) {
        sgk_logical_offset(x, y);
        if (sgk_clip_rect(&disp->clip_area, &x, &y, &w, &h))
            return;
        sgk_buffer_offset(x, y);
        sgk_write_rect(disp, x, y, w, h, color);
    } else {
        sgk_draw_hline(disp, x, y, w - 1, color);
        sgk_draw_vline(disp, x, y + 1, h - 1, color);
        sgk_draw_vline(disp, x + w - 1, y, h - 1, color);
        sgk_draw_hline(disp, x + 1, y + h - 1, w - 1, color);
    }
}

void sgk_draw_round_rect(sgk_display_t *disp, sgk_int_t x, sgk_int_t y,
                         sgk_int_t w, sgk_int_t h, sgk_int_t r, int is_filled,
                         sgk_color_t color) {
    sgk_normalize_rect(&x, &y, &w, &h);
    if (r == 0 || w <= 2 || h <= 2) {
        sgk_draw_rect(disp, x, y, w, h, is_filled, color);
        return;
    }
    sgk_int_t iw = w >> 1;
    sgk_int_t ih = h >> 1;
    if (r < 0)
        r = -r;
    if (r > iw)
        r = iw;
    if (r > ih)
        r = ih;
    iw = w - (r << 1);
    ih = h - (r << 1);
    if (is_filled != 0) {
        sgk_draw_rect(disp, x, y + r, w, ih, 1, color);
        sgk_draw_filled_circle_section(disp, x + r, y + r, r, iw - 1, ih - 1,
                                       color);
    } else {
        sgk_draw_hline(disp, x + r, y, iw, color);
        sgk_draw_hline(disp, x + r, y + h - 1, iw, color);
        sgk_draw_vline(disp, x, y + r, ih, color);
        sgk_draw_vline(disp, x + w - 1, y + r, ih, color);
        sgk_draw_circle_section(disp, x + r, y + r, r, iw - 1, ih - 1, color);
    }
}
