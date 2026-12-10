// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#include "sgk_line.h"
#include "sgk_common.h"

void sgk_draw_point(sgk_display_t *disp, sgk_int_t x, sgk_int_t y,
                    sgk_color_t color) {
    sgk_logical_offset(x, y);
    if (!sgk_area_intersects(&disp->clip_area, x, y, x, y))
        return;
    sgk_buffer_offset(x, y);
    disp->write_pixel(&disp->fb, x, y, color);
}

void sgk_draw_hline(sgk_display_t *disp, sgk_int_t x, sgk_int_t y,
                    sgk_int_t len, sgk_color_t color) {
    sgk_logical_offset(x, y);
    if (y < disp->clip_area.top || y > disp->clip_area.bottom)
        return;
    sgk_normalize_line(&x, &len);
    if (sgk_clip_line(&x, &len, disp->clip_area.left, disp->clip_area.right))
        return;
    sgk_buffer_offset(x, y);
    sgk_write_hpixel(disp, x, y, len, color);
}

void sgk_draw_vline(sgk_display_t *disp, sgk_int_t x, sgk_int_t y,
                    sgk_int_t len, sgk_color_t color) {
    sgk_logical_offset(x, y);
    if (x < disp->clip_area.left || x > disp->clip_area.right)
        return;
    sgk_normalize_line(&y, &len);
    if (sgk_clip_line(&y, &len, disp->clip_area.top, disp->clip_area.bottom))
        return;
    sgk_buffer_offset(x, y);
    sgk_write_vpixel(disp, x, y, len, color);
}

void sgk_draw_line(sgk_display_t *disp, sgk_int_t x0, sgk_int_t y0,
                   sgk_int_t x1, sgk_int_t y1, sgk_color_t color) {
    sgk_int_t dx, dy, sx, sy, err;
    dx = x1 - x0;
    dy = y1 - y0;
    sx = 1, sy = 1;
    if (dx < 0) {
        dx = -dx;
        sx = -1;
    }
    if (dy < 0) {
        dy = -dy;
        sy = -1;
    }
    if (dx > dy) {
        for (err = dx >> 1; x0 != x1; x0 += sx) {
            sgk_draw_point(disp, x0, y0, color);
            err -= dy;
            if (err < 0) {
                y0 += sy;
                err += dx;
            }
        }
    } else {
        for (err = dy >> 1; y0 != y1; y0 += sy) {
            sgk_draw_point(disp, x0, y0, color);
            err -= dx;
            if (err < 0) {
                x0 += sx;
                err += dy;
            }
        }
    }
    sgk_draw_point(disp, x1, y1, color);
}
