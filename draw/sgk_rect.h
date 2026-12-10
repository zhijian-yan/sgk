// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#ifndef SGK_RECT_H
#define SGK_RECT_H

#include "display/sgk_display.h"

#ifdef __cplusplus
extern "C" {
#endif

void sgk_draw_rect(sgk_display_t *disp, sgk_int_t x, sgk_int_t y, sgk_int_t w,
                   sgk_int_t h, int is_filled, sgk_color_t color);
void sgk_draw_round_rect(sgk_display_t *disp, sgk_int_t x, sgk_int_t y,
                         sgk_int_t w, sgk_int_t h, sgk_int_t r, int is_filled,
                         sgk_color_t color);

#ifdef __cplusplus
}
#endif

#endif
