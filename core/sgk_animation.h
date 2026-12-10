// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#ifndef SGK_ANIMATION_H
#define SGK_ANIMATION_H

#include "display/sgk_display.h"

#define SGK_ANIM_PLAY_FRAC_BITS 14

#if SGK_ANIM_PLAY_FRAC_BITS < 1 || SGK_ANIM_PLAY_FRAC_BITS > 14
#error "SGK_ANIM_PLAY_FRAC_BITS must be between 1 and 14"
#endif

#define SGK_ANIM_PLAY_SCALE (1 << SGK_ANIM_PLAY_FRAC_BITS)

#ifdef __cplusplus
extern "C" {
#endif

typedef int16_t (*sgk_animation_path_t)(uint16_t at);
typedef void (*sgk_animation_cb_t)(sgk_animation_t *anim, void *user_data);

struct sgk_animation {
    struct sgk_list_head node;
    sgk_animation_path_t path;
    sgk_animation_cb_t cb;
    void *user_data;
    sgk_widget_t *widget;
    sgk_int_t *var;
    sgk_int_t start;
    sgk_int_t target;
    uint16_t duration;
    uint16_t remaind;
    uint16_t delay;
    uint8_t repeat;
    uint8_t flags;
};

void sgk_animation_init(sgk_animation_t *anim, sgk_widget_t *widget,
                        sgk_int_t *var, sgk_animation_path_t path,
                        sgk_animation_cb_t cb, void *user_data);
void sgk_animation_set(sgk_animation_t *anim, uint16_t duration,
                       sgk_int_t start, sgk_int_t end, uint16_t delay,
                       uint8_t repeat);
void sgk_animation_apply(sgk_display_t *disp, sgk_animation_t *anim,
                         uint16_t elapsed);
int sgk_animation_play(sgk_display_t *disp, sgk_animation_t *anim);
int sgk_animation_stop(sgk_display_t *disp, sgk_animation_t *anim);
void sgk_animation_set_loop(sgk_animation_t *anim, int enable);
void sgk_animation_set_reverse(sgk_animation_t *anim, int enable);

#ifdef __cplusplus
}
#endif

#endif
