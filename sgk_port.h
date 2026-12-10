// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#ifndef SGK_PORT_H
#define SGK_PORT_H

#ifdef __cplusplus
extern "C" {
#endif

static inline int sgk_lock(void) {
    return 0;
}

static inline void sgk_unlock(int sgk_lock_state) {
    (void)sgk_lock_state;
}

#ifdef __cplusplus
}
#endif

#endif
