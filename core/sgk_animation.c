// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#include "sgk_animation.h"
#include "sgk_core.h"
#include "sgk_list.h"

#define SGK_ANIM_FLAG_LOOP    0
#define SGK_ANIM_FLAG_REVERSE 1
#define SGK_ANIM_FLAG_SHIFT   0

#define sgk_animation_flag_get(param, flag) \
    sgk_flag_get(uint8_t, param, SGK_ANIM_FLAG_SHIFT, flag)
#define sgk_animation_flag_set(param, flag) \
    sgk_flag_set(uint8_t, param, SGK_ANIM_FLAG_SHIFT, flag)
#define sgk_animation_flag_reset(param, flag) \
    sgk_flag_reset(uint8_t, param, SGK_ANIM_FLAG_SHIFT, flag)

void sgk_animation_init(sgk_animation_t *anim, sgk_widget_t *widget,
                        sgk_int_t *var, sgk_animation_path_t path,
                        sgk_animation_cb_t cb, void *user_data) {
    memset(anim, 0, sizeof(sgk_animation_t));
    sgk_init_list_head(&anim->node);
    anim->widget = widget;
    anim->var = var;
    anim->path = path;
    anim->cb = cb;
    anim->user_data = user_data;
}

void sgk_animation_set(sgk_animation_t *anim, uint16_t duration,
                       sgk_int_t start, sgk_int_t end, uint16_t delay,
                       uint8_t repeat) {
    anim->duration = duration;
    anim->remaind = duration;
    anim->delay = delay;
    anim->start = start;
    anim->target = end - start;
    anim->repeat = repeat;
}

static int sgk_animation_end(sgk_animation_t *anim) {
    uint8_t loop = sgk_animation_flag_get(anim->flags, SGK_ANIM_FLAG_LOOP);
    if (anim->repeat == 0 && !loop) {
        sgk_list_del(&anim->node);
        return 1;
    }
    if (!loop)
        --anim->repeat;
    anim->remaind = anim->duration;
    return 0;
}

static int sgk_animation_at(sgk_animation_t *anim, uint16_t *at,
                            uint16_t elapsed) {
    if (anim->delay) {
        if (anim->delay >= elapsed) {
            anim->delay -= elapsed;
            return 0;
        } else {
            elapsed -= anim->delay;
            anim->delay = 0;
        }
    }
    uint16_t duration = anim->duration;
    uint16_t remaind = anim->remaind;
    if (remaind > elapsed) {
        remaind -= elapsed;
        anim->remaind = remaind;
    } else {
        remaind = 0;
        if (sgk_animation_end(anim))
            return 1;
    }
    if (duration == 0)
        return 1;
    *at = (uint16_t)((((uint32_t)(duration - remaind) << 16) - 1) / duration);
    return 0;
}

void sgk_animation_apply(sgk_display_t *disp, sgk_animation_t *anim,
                         uint16_t elapsed) {
    if (elapsed == 0)
        return;
    sgk_int_t pos = anim->start;
    uint16_t at = 0;
    int end = sgk_animation_at(anim, &at, elapsed);
    if (!sgk_animation_flag_get(anim->flags, SGK_ANIM_FLAG_REVERSE)) {
        if (end)
            pos += anim->target;
    } else
        at = anim->duration - at;
    if (!end)
        pos += ((anim->target * (int32_t)anim->path(at)) >>
                SGK_ANIM_PLAY_FRAC_BITS);
    if (*anim->var != pos) {
        sgk_invalidate_widget(disp, anim->widget);
        *anim->var = pos;
        sgk_invalidate_widget(disp, anim->widget);
    }
    if (end && anim->cb)
        anim->cb(anim, anim->user_data);
}

int sgk_animation_play(sgk_display_t *disp, sgk_animation_t *anim) {
    if (sgk_list_empty(&anim->node)) {
        sgk_list_add_tail(&anim->node, &disp->anim_head);
        return 0;
    }
    return -1;
}

int sgk_animation_stop(sgk_display_t *disp, sgk_animation_t *anim) {
    if (sgk_list_empty(&anim->node))
        return -1;
    sgk_list_del(&anim->node);
    return 0;
}

void sgk_animation_set_loop(sgk_animation_t *anim, int enable) {
    if (enable)
        sgk_animation_flag_set(anim->flags, SGK_ANIM_FLAG_LOOP);
    else
        sgk_animation_flag_reset(anim->flags, SGK_ANIM_FLAG_LOOP);
}

void sgk_animation_set_reverse(sgk_animation_t *anim, int enable) {
    if (enable)
        sgk_animation_flag_set(anim->flags, SGK_ANIM_FLAG_REVERSE);
    else
        sgk_animation_flag_reset(anim->flags, SGK_ANIM_FLAG_REVERSE);
}
