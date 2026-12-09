// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#include "sgc_animation.h"
#include "sgc_core.h"
#include "sgc_list.h"

#define SGC_ANIM_FLAG_LOOP    0
#define SGC_ANIM_FLAG_REVERSE 1
#define SGC_ANIM_FLAG_SHIFT   0

#define sgc_animation_flag_get(param, flag) \
    sgc_flag_get(uint8_t, param, SGC_ANIM_FLAG_SHIFT, flag)
#define sgc_animation_flag_set(param, flag) \
    sgc_flag_set(uint8_t, param, SGC_ANIM_FLAG_SHIFT, flag)
#define sgc_animation_flag_reset(param, flag) \
    sgc_flag_reset(uint8_t, param, SGC_ANIM_FLAG_SHIFT, flag)

void sgc_animation_init(sgc_animation_t *anim, sgc_widget_t *widget,
                        sgc_int_t *var, sgc_animation_path_t path,
                        sgc_animation_cb_t cb, void *user_data) {
    memset(anim, 0, sizeof(sgc_animation_t));
    sgc_init_list_head(&anim->node);
    anim->widget = widget;
    anim->var = var;
    anim->path = path;
    anim->cb = cb;
    anim->user_data = user_data;
}

void sgc_animation_set(sgc_animation_t *anim, uint16_t duration,
                       sgc_int_t start, sgc_int_t end, uint16_t delay,
                       uint8_t repeat) {
    anim->duration = duration;
    anim->remaind = duration;
    anim->delay = delay;
    anim->start = start;
    anim->target = end - start;
    anim->repeat = repeat;
}

static int sgc_animation_end(sgc_animation_t *anim) {
    uint8_t loop = sgc_animation_flag_get(anim->flags, SGC_ANIM_FLAG_LOOP);
    if (anim->repeat == 0 && !loop) {
        sgc_list_del(&anim->node);
        return 1;
    }
    if (!loop)
        --anim->repeat;
    anim->remaind = anim->duration;
    return 0;
}

static int sgc_animation_at(sgc_animation_t *anim, uint16_t *at,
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
        if (sgc_animation_end(anim))
            return 1;
    }
    if (duration == 0)
        return 1;
    *at = (uint16_t)((((uint32_t)(duration - remaind) << 16) - 1) / duration);
    return 0;
}

void sgc_animation_apply(sgc_display_t *disp, sgc_animation_t *anim,
                         uint16_t elapsed) {
    if (elapsed == 0)
        return;
    sgc_int_t pos = anim->start;
    uint16_t at = 0;
    int end = sgc_animation_at(anim, &at, elapsed);
    if (!sgc_animation_flag_get(anim->flags, SGC_ANIM_FLAG_REVERSE)) {
        if (end)
            pos += anim->target;
    } else
        at = anim->duration - at;
    if (!end)
        pos += ((anim->target * (int32_t)anim->path(at)) >>
                SGC_ANIM_PLAY_FRAC_BITS);
    if (*anim->var != pos) {
        sgc_invalidate_widget(disp, anim->widget);
        *anim->var = pos;
        sgc_invalidate_widget(disp, anim->widget);
    }
    if (end && anim->cb)
        anim->cb(anim, anim->user_data);
}

int sgc_animation_play(sgc_display_t *disp, sgc_animation_t *anim) {
    if (sgc_list_empty(&anim->node)) {
        sgc_list_add_tail(&anim->node, &disp->anim_head);
        return 0;
    }
    return -1;
}

int sgc_animation_stop(sgc_display_t *disp, sgc_animation_t *anim) {
    if (sgc_list_empty(&anim->node))
        return -1;
    sgc_list_del(&anim->node);
    return 0;
}

void sgc_animation_set_loop(sgc_animation_t *anim, int enable) {
    if (enable)
        sgc_animation_flag_set(anim->flags, SGC_ANIM_FLAG_LOOP);
    else
        sgc_animation_flag_reset(anim->flags, SGC_ANIM_FLAG_LOOP);
}

void sgc_animation_set_reverse(sgc_animation_t *anim, int enable) {
    if (enable)
        sgc_animation_flag_set(anim->flags, SGC_ANIM_FLAG_REVERSE);
    else
        sgc_animation_flag_reset(anim->flags, SGC_ANIM_FLAG_REVERSE);
}
