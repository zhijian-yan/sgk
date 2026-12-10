// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#include "sgk_string.h"
#include "draw/sgk_bitmap.h"
#include "sgk_builtin_font.h"
#include <stdarg.h>
#include <stdio.h>

void sgk_show_string(sgk_display_t *disp, sgk_int_t x, sgk_int_t y,
                     const char *str, sgk_int_t length, sgk_align_t align,
                     sgk_dir_t dir, sgk_color_t color) {
    sgk_int_t i;
    sgk_int_t fontwidth = 8;
    sgk_int_t fontheight = 16;
    sgk_int_t fontsize = (fontheight + 7) / 8 * fontwidth;
    switch (dir) {
        case SGK_DIR_UP:
            sgk_align(&x, &y, fontwidth * length, fontheight, align);
            for (i = 0; i < length; ++i)
                sgk_draw_bitmap_1bpp(
                    disp, x + i * fontwidth, y, fontwidth, fontheight,
                    &sgk_builtin_fixedsys_8x16[(str[i] - ' ') * fontsize],
                    color);
            break;
        case SGK_DIR_RIGHT:
            sgk_align(&x, &y, fontheight, fontwidth * length, align);
            for (i = 0; i < length; ++i)
                sgk_draw_bitmap_1bpp(
                    disp, x, y + i * fontwidth, fontwidth, fontheight,
                    &sgk_builtin_fixedsys_8x16[(str[i] - ' ') * fontsize],
                    color);
            break;
        case SGK_DIR_LEFT:
            sgk_align(&x, &y, fontheight, fontwidth * length, align);
            y += (length - 1) * fontwidth;
            for (i = 0; i < length; ++i)
                sgk_draw_bitmap_1bpp(
                    disp, x, y - i * fontwidth, fontwidth, fontheight,
                    &sgk_builtin_fixedsys_8x16[(str[i] - ' ') * fontsize],
                    color);
            break;
        case SGK_DIR_DOWN:
            sgk_align(&x, &y, fontwidth * length, fontheight, align);
            x += (length - 1) * fontwidth;
            for (i = 0; i < length; ++i)
                sgk_draw_bitmap_1bpp(
                    disp, x - i * fontwidth, y, fontwidth, fontheight,
                    &sgk_builtin_fixedsys_8x16[(str[i] - ' ') * fontsize],
                    color);
            break;
    }
}

int sgk_show_format(sgk_display_t *disp, sgk_int_t x, sgk_int_t y,
                    sgk_align_t align, sgk_dir_t dir, sgk_color_t color,
                    const char *format, ...) {
    char buffer[SGK_FORMAT_STRING_BUFFERSIZE];
    va_list args;
    va_start(args, format);
    int length = vsnprintf(buffer, SGK_FORMAT_STRING_BUFFERSIZE, format, args);
    va_end(args);
    sgk_show_string(disp, x, y, buffer, length, align, dir, color);
    return length;
}

void sgk_show_string_default(sgk_display_t *disp, sgk_int_t x, sgk_int_t y,
                             const char *str, sgk_int_t length,
                             sgk_color_t color) {
    sgk_show_string(disp, x, y, str, length, SGK_ALIGN_DEFAULT, SGK_DIR_DEFAULT,
                    color);
}

int sgk_show_format_default(sgk_display_t *disp, sgk_int_t x, sgk_int_t y,
                            sgk_color_t color, const char *format, ...) {
    char buffer[SGK_FORMAT_STRING_BUFFERSIZE];
    va_list args;
    va_start(args, format);
    int length = vsnprintf(buffer, SGK_FORMAT_STRING_BUFFERSIZE, format, args);
    va_end(args);
    sgk_show_string(disp, x, y, buffer, length, SGK_ALIGN_DEFAULT,
                    SGK_DIR_DEFAULT, color);
    return length;
}
