// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#include "sgk_pixel.h"

static inline uint8_t *sgk_get_pixel(sgk_framebuffer_t *fb, sgk_int_t x,
                                     sgk_int_t y, size_t pixel_size,
                                     sgk_int_t shift) {
    return (uint8_t *)fb->buffer +
           (x + (y >> shift) * fb->slice_width) * pixel_size;
}

void sgk_write_pixel_1bpp(sgk_framebuffer_t *fb, sgk_int_t x, sgk_int_t y,
                          sgk_color_t format_color) {
    uint8_t *pixel = sgk_get_pixel(fb, x, y, 1, 3);
    uint8_t mask = (uint8_t)(1U << (y & 7));
    switch (format_color) {
        case SGK_MONO_BLACK:
            *(uint8_t *)pixel &= ~mask;
            break;
        case SGK_MONO_WHITE:
            *(uint8_t *)pixel |= mask;
            break;
        case SGK_MONO_INVERT:
            *(uint8_t *)pixel ^= mask;
            break;
    }
}

void sgk_write_pixel_8bpp(sgk_framebuffer_t *fb, sgk_int_t x, sgk_int_t y,
                          sgk_color_t format_color) {
    uint8_t *pixel = sgk_get_pixel(fb, x, y, 1, 0);
    *(uint8_t *)pixel = (uint8_t)format_color;
}

void sgk_write_pixel_16bpp(sgk_framebuffer_t *fb, sgk_int_t x, sgk_int_t y,
                           sgk_color_t format_color) {
    uint8_t *pixel = sgk_get_pixel(fb, x, y, 2, 0);
    *(uint16_t *)pixel = (uint16_t)format_color;
}

void sgk_write_pixel_24bpp(sgk_framebuffer_t *fb, sgk_int_t x, sgk_int_t y,
                           sgk_color_t format_color) {
    uint8_t *pixel = sgk_get_pixel(fb, x, y, 3, 0);
    *(uint8_t *)pixel = (uint8_t)format_color;
    *((uint8_t *)pixel + 1) = (uint8_t)(format_color >> 8);
    *((uint8_t *)pixel + 2) = (uint8_t)(format_color >> 16);
}

void sgk_write_pixel_32bpp(sgk_framebuffer_t *fb, sgk_int_t x, sgk_int_t y,
                           sgk_color_t format_color) {
    uint8_t *pixel = sgk_get_pixel(fb, x, y, 4, 0);
    *(uint32_t *)pixel = (uint32_t)format_color;
}

void sgk_write_pixel_hline_1bpp(sgk_framebuffer_t *fb, sgk_int_t x, sgk_int_t y,
                                sgk_int_t len, sgk_color_t format_color) {
    uint8_t *pixel = sgk_get_pixel(fb, x, y, 1, 3);
    uint8_t mask = (uint8_t)(1U << (y & 7));
    for (sgk_int_t i = 0; i < len; ++i) {
        switch (format_color) {
            case SGK_MONO_BLACK:
                *(uint8_t *)pixel &= ~mask;
                break;
            case SGK_MONO_WHITE:
                *(uint8_t *)pixel |= mask;
                break;
            case SGK_MONO_INVERT:
                *(uint8_t *)pixel ^= mask;
                break;
        }
        pixel += 1;
    }
}

void sgk_write_pixel_hline_8bpp(sgk_framebuffer_t *fb, sgk_int_t x, sgk_int_t y,
                                sgk_int_t len, sgk_color_t format_color) {
    uint8_t *pixel = sgk_get_pixel(fb, x, y, 1, 0);
    for (sgk_int_t i = 0; i < len; ++i) {
        *(uint8_t *)pixel = (uint8_t)format_color;
        pixel += 1;
    }
}

void sgk_write_pixel_hline_16bpp(sgk_framebuffer_t *fb, sgk_int_t x,
                                 sgk_int_t y, sgk_int_t len,
                                 sgk_color_t format_color) {
    uint8_t *pixel = sgk_get_pixel(fb, x, y, 2, 0);
    for (sgk_int_t i = 0; i < len; ++i) {
        *(uint16_t *)pixel = (uint16_t)format_color;
        pixel += 2;
    }
}

void sgk_write_pixel_hline_24bpp(sgk_framebuffer_t *fb, sgk_int_t x,
                                 sgk_int_t y, sgk_int_t len,
                                 sgk_color_t format_color) {
    uint8_t *pixel = sgk_get_pixel(fb, x, y, 3, 0);
    for (sgk_int_t i = 0; i < len; ++i) {
        *(uint8_t *)pixel = (uint8_t)format_color;
        *((uint8_t *)pixel + 1) = (uint8_t)(format_color >> 8);
        *((uint8_t *)pixel + 2) = (uint8_t)(format_color >> 16);
        pixel += 3;
    }
}

void sgk_write_pixel_hline_32bpp(sgk_framebuffer_t *fb, sgk_int_t x,
                                 sgk_int_t y, sgk_int_t len,
                                 sgk_color_t format_color) {
    uint8_t *pixel = sgk_get_pixel(fb, x, y, 4, 0);
    for (sgk_int_t i = 0; i < len; ++i) {
        *(uint32_t *)pixel = (uint32_t)format_color;
        pixel += 4;
    }
}
