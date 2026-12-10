// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#ifndef SGK_CIRCLE_H
#define SGK_CIRCLE_H

#include "display/sgk_display.h"

#ifdef __cplusplus
extern "C" {
#endif

void sgk_draw_circle(sgk_display_t *disp, sgk_int_t xc, sgk_int_t yc,
                     sgk_int_t r, sgk_int_t is_filled, sgk_color_t color);
void sgk_draw_circle_with_diameter(sgk_display_t *disp, sgk_int_t x,
                                   sgk_int_t y, sgk_int_t d,
                                   sgk_int_t is_filled, sgk_color_t color);
void sgk_draw_ellipse(sgk_display_t *disp, sgk_int_t xc, sgk_int_t yc,
                      sgk_int_t rx, sgk_int_t ry, sgk_int_t is_filled,
                      sgk_color_t color);

#ifdef __cplusplus
}
#endif

#endif
