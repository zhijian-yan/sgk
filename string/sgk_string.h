// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#ifndef SGK_STRING_H
#define SGK_STRING_H

#include "core/sgk_types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SGK_FORMAT_STRING_BUFFERSIZE (128)

static inline void sgk_align(sgk_int_t *x, sgk_int_t *y, sgk_int_t w,
                             sgk_int_t h, sgk_align_t align) {
    switch (align) {
        case SGK_ALIGN_UP_LEFT:
            break;
        case SGK_ALIGN_UP_RIGHT:
            *x -= w - 1;
            break;
        case SGK_ALIGN_DOWN_LEFT:
            *y -= h - 1;
            break;
        case SGK_ALIGN_DOWN_RIGHT:
            *x -= w - 1;
            *y -= h - 1;
            break;
        case SGK_ALIGN_CENTER:
            *x -= w / 2;
            *y -= h / 2;
            break;
        case SGK_ALIGN_UP_CENTER:
            *x -= w / 2;
            break;
        case SGK_ALIGN_DOWN_CENTER:
            *x -= w / 2;
            *y -= h - 1;
            break;
        case SGK_ALIGN_LEFT_CENTER:
            *y -= h / 2;
            break;
        case SGK_ALIGN_RIGHT_CENTER:
            *x -= w - 1;
            *y -= h / 2;
            break;
    }
}

void sgk_show_string(sgk_display_t *disp, sgk_int_t x, sgk_int_t y,
                     const char *str, sgk_int_t length, sgk_align_t align,
                     sgk_dir_t dir, sgk_color_t color);
int sgk_show_format(sgk_display_t *disp, sgk_int_t x, sgk_int_t y,
                    sgk_align_t align, sgk_dir_t dir, sgk_color_t color,
                    const char *format, ...);
void sgk_show_string_default(sgk_display_t *disp, sgk_int_t x, sgk_int_t y,
                             const char *str, sgk_int_t length,
                             sgk_color_t color);
int sgk_show_format_default(sgk_display_t *disp, sgk_int_t x, sgk_int_t y,
                            sgk_color_t color, const char *format, ...);

#ifdef __cplusplus
}
#endif

#endif
