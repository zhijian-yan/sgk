// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#ifndef SGK_TYPES_H
#define SGK_TYPES_H

#include <stdint.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef int16_t sgk_int_t;
typedef uint32_t sgk_color_t;

#define sgk_flag_get(type, param, shift, flag) \
    ((param) & (type)((type)1U << ((flag) + (shift))))
#define sgk_flag_set(type, param, shift, flag) \
    ((param) |= (type)((type)1U << ((flag) + (shift))))
#define sgk_flag_reset(type, param, shift, flag) \
    ((param) &= (type) ~(type)((type)1U << ((flag) + (shift))))

typedef enum {
    SGK_MONO_BLACK = 0,
    SGK_MONO_WHITE = 1,
    SGK_MONO_INVERT = 2,
} sgk_mono_color_t;

typedef enum {
    SGK_DIR_UP = 0,
    SGK_DIR_RIGHT,
    SGK_DIR_DOWN,
    SGK_DIR_LEFT,
} sgk_dir_t;

#define SGK_DIR_DEFAULT SGK_DIR_UP

/**
 * alignment:
 *
 *     up_left           up_center           up_right
 *             +-------------+-------------+
 *             |                           |
 *             |                           |
 * left_center +        center(x,y)        + right_center
 *             |                           |
 *             |                           |
 *             +-------------+-------------+
 *   down_left          down_center          down_right
 */

typedef enum {
    SGK_ALIGN_UP_LEFT = 0,
    SGK_ALIGN_UP_RIGHT,
    SGK_ALIGN_DOWN_LEFT,
    SGK_ALIGN_DOWN_RIGHT,
    SGK_ALIGN_CENTER,
    SGK_ALIGN_UP_CENTER,
    SGK_ALIGN_DOWN_CENTER,
    SGK_ALIGN_LEFT_CENTER,
    SGK_ALIGN_RIGHT_CENTER,
} sgk_align_t;

#define SGK_ALIGN_DEFAULT SGK_ALIGN_UP_LEFT

typedef struct {
    sgk_int_t left;
    sgk_int_t top;
    sgk_int_t right;
    sgk_int_t bottom;
} sgk_area_t;

typedef struct {
    sgk_int_t x;
    sgk_int_t y;
    sgk_int_t w;
    sgk_int_t h;
} sgk_rect_t;

struct sgk_list_head {
    struct sgk_list_head *next;
    struct sgk_list_head *prev;
};

typedef struct sgk_display sgk_display_t;
typedef struct sgk_widget sgk_widget_t;
typedef struct sgk_animation sgk_animation_t;

#ifdef __cplusplus
}
#endif

#endif
