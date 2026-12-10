// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#ifndef SGK_CORE_H
#define SGK_CORE_H

#include "sgk_types.h"

#ifdef __cplusplus
extern "C" {
#endif

int sgk_draw(sgk_display_t *disp, sgk_area_t *flush_area, uint16_t elapsed);
int sgk_set_clip_area(sgk_display_t *disp, sgk_int_t left, sgk_int_t top,
                      sgk_int_t right, sgk_int_t bottom);
void sgk_restore_clip_area(sgk_display_t *disp);
void sgk_invalidate_area(sgk_display_t *disp, sgk_int_t left, sgk_int_t top,
                         sgk_int_t right, sgk_int_t bottom);
int sgk_invalidate_widget(sgk_display_t *disp, sgk_widget_t *widget);
void sgk_invalidate_display(sgk_display_t *disp);
void sgk_set_invalidate_full_screen(sgk_display_t *disp, uint8_t enable);

#ifdef __cplusplus
}
#endif

#endif
