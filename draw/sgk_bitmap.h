// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#ifndef SGK_BITMAP_H
#define SGK_BITMAP_H

#include "display/sgk_display.h"

#ifdef __cplusplus
extern "C" {
#endif

void sgk_draw_bitmap_1bpp(sgk_display_t *disp, sgk_int_t x, sgk_int_t y,
                          sgk_int_t w, sgk_int_t h, const uint8_t *bitmap,
                          sgk_color_t color);
void sgk_draw_bitmap(sgk_display_t *disp, sgk_int_t x, sgk_int_t y, sgk_int_t w,
                     sgk_int_t h, const uint8_t *bitmap);

#ifdef __cplusplus
}
#endif

#endif
