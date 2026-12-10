// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#ifndef SGK_LINE_H
#define SGK_LINE_H

#include "display/sgk_display.h"

#ifdef __cplusplus
extern "C" {
#endif

void sgk_draw_point(sgk_display_t *disp, sgk_int_t x, sgk_int_t y,
                    sgk_color_t color);
void sgk_draw_hline(sgk_display_t *disp, sgk_int_t x, sgk_int_t y,
                    sgk_int_t len, sgk_color_t color);
void sgk_draw_vline(sgk_display_t *disp, sgk_int_t x, sgk_int_t y,
                    sgk_int_t len, sgk_color_t color);
void sgk_draw_line(sgk_display_t *disp, sgk_int_t x0, sgk_int_t y0,
                   sgk_int_t x1, sgk_int_t y1, sgk_color_t color);

#ifdef __cplusplus
}
#endif

#endif
