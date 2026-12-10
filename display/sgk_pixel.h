// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#ifndef SGK_PIXEL_H
#define SGK_PIXEL_H

#include "sgk_display.h"

#ifdef __cplusplus
extern "C" {
#endif

void sgk_write_pixel_1bpp(sgk_framebuffer_t *fb, sgk_int_t x, sgk_int_t y,
                          sgk_color_t format_color);
void sgk_write_pixel_8bpp(sgk_framebuffer_t *fb, sgk_int_t x, sgk_int_t y,
                          sgk_color_t format_color);
void sgk_write_pixel_16bpp(sgk_framebuffer_t *fb, sgk_int_t x, sgk_int_t y,
                           sgk_color_t format_color);
void sgk_write_pixel_24bpp(sgk_framebuffer_t *fb, sgk_int_t x, sgk_int_t y,
                           sgk_color_t format_color);
void sgk_write_pixel_32bpp(sgk_framebuffer_t *fb, sgk_int_t x, sgk_int_t y,
                           sgk_color_t format_color);
void sgk_write_pixel_hline_1bpp(sgk_framebuffer_t *fb, sgk_int_t x, sgk_int_t y,
                                sgk_int_t len, sgk_color_t format_color);
void sgk_write_pixel_hline_8bpp(sgk_framebuffer_t *fb, sgk_int_t x, sgk_int_t y,
                                sgk_int_t len, sgk_color_t format_color);
void sgk_write_pixel_hline_16bpp(sgk_framebuffer_t *fb, sgk_int_t x,
                                 sgk_int_t y, sgk_int_t len,
                                 sgk_color_t format_color);
void sgk_write_pixel_hline_24bpp(sgk_framebuffer_t *fb, sgk_int_t x,
                                 sgk_int_t y, sgk_int_t len,
                                 sgk_color_t format_color);
void sgk_write_pixel_hline_32bpp(sgk_framebuffer_t *fb, sgk_int_t x,
                                 sgk_int_t y, sgk_int_t len,
                                 sgk_color_t format_color);

#ifdef __cplusplus
}
#endif

#endif
