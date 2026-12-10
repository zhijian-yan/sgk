// SPDX-License-Identifier: MIT
// Copyright (c) 2025-2026 Zhijian Yan

#include "sgk_circle.h"
#include "sgk_common.h"
#include "sgk_line.h"

/**
 * +-----------> X
 * |    6 7
 * | 5       8
 * | 4       1
 * |    3 2
 * v
 * Y
 */

void sgk_draw_circle_section(sgk_display_t *disp, sgk_int_t xc, sgk_int_t yc,
                             sgk_int_t r, sgk_int_t offset_x,
                             sgk_int_t offset_y, sgk_color_t color) {
    if (r == 0)
        return;
    sgk_int_t x, y, f, ddf_x, ddf_y;
    x = 0;
    y = r;
    f = 1 - r;
    ddf_x = 1;
    ddf_y = -2 * r;
    for (;;) {
        if (f >= 0) {
            --y;
            ddf_y += 2;
            f += ddf_y;
        }
        ++x;
        ddf_x += 2;
        f += ddf_x;
        if (x > y)
            break;
        sgk_draw_point(disp, xc + y + offset_x, yc + x + offset_y, color); // 1
        sgk_draw_point(disp, xc - y, yc + x + offset_y, color);            // 4
        sgk_draw_point(disp, xc - y, yc - x, color);                       // 5
        sgk_draw_point(disp, xc + y + offset_x, yc - x, color);            // 8
        if (x == y)
            break;
        sgk_draw_point(disp, xc + x + offset_x, yc + y + offset_y, color); // 2
        sgk_draw_point(disp, xc - x, yc + y + offset_y, color);            // 3
        sgk_draw_point(disp, xc - x, yc - y, color);                       // 6
        sgk_draw_point(disp, xc + x + offset_x, yc - y, color);            // 7
    }
}

void sgk_draw_filled_circle_section(sgk_display_t *disp, sgk_int_t xc,
                                    sgk_int_t yc, sgk_int_t r,
                                    sgk_int_t offset_x, sgk_int_t offset_y,
                                    sgk_color_t color) {
    if (r == 0)
        return;
    sgk_int_t x, y, f, ddf_x, ddf_y, len;
    x = 0;
    y = r;
    f = 1 - r;
    ddf_x = 1;
    ddf_y = -2 * r;
    for (;;) {
        if (f >= 0) {
            len = x + x + offset_x + 1;
            sgk_draw_hline(disp, xc - x, yc + y + offset_y, len, color); // 3, 2
            sgk_draw_hline(disp, xc - x, yc - y, len, color);            // 6, 7
            --y;
            ddf_y += 2;
            f += ddf_y;
        }
        ++x;
        ddf_x += 2;
        f += ddf_x;
        if (x > y)
            break;
        len = y + y + offset_x + 1;
        sgk_draw_hline(disp, xc - y, yc + x + offset_y, len, color); // 4, 1
        sgk_draw_hline(disp, xc - y, yc - x, len, color);            // 5, 8
        if (x == y)
            break;
    }
}

static void sgk_draw_circle_with_offset(sgk_display_t *disp, sgk_int_t xc,
                                        sgk_int_t yc, sgk_int_t r,
                                        sgk_int_t offset, sgk_int_t is_filled,
                                        sgk_color_t color) {
    if (is_filled == 0 && r > 0) {
        if (offset == 0) {
            sgk_draw_point(disp, xc + r, yc, color); // 8, 1
            sgk_draw_point(disp, xc, yc + r, color); // 3, 2
            sgk_draw_point(disp, xc - r, yc, color); // 5, 4
            sgk_draw_point(disp, xc, yc - r, color); // 6, 7
        }
        sgk_draw_circle_section(disp, xc, yc, r, offset, offset, color);
    } else {
        if (offset == 0)
            sgk_draw_hline(disp, xc - r, yc, r + r + 1, color);
        sgk_draw_filled_circle_section(disp, xc, yc, r, offset, offset, color);
    }
}

void sgk_draw_circle(sgk_display_t *disp, sgk_int_t xc, sgk_int_t yc,
                     sgk_int_t r, sgk_int_t is_filled, sgk_color_t color) {
    if (r < 0)
        r = -r;
    sgk_logical_offset(xc, yc);
    if (!sgk_area_intersects(&disp->clip_area, xc - r, yc - r, xc + r, yc + r))
        return;
    xc -= disp->logical_x;
    yc -= disp->logical_y;
    sgk_draw_circle_with_offset(disp, xc, yc, r, 0, is_filled, color);
}

void sgk_draw_circle_with_diameter(sgk_display_t *disp, sgk_int_t x,
                                   sgk_int_t y, sgk_int_t d,
                                   sgk_int_t is_filled, sgk_color_t color) {
    if (d < 0)
        d = -d;
    if (d == 2) {
        sgk_draw_hline(disp, x, y, 2, color);
        sgk_draw_hline(disp, x, y + 1, 2, color);
        return;
    }
    sgk_logical_offset(x, y);
    if (!sgk_area_intersects(&disp->clip_area, x, y, x + d - 1, y + d - 1))
        return;
    x -= disp->logical_x;
    y -= disp->logical_y;
    sgk_int_t r = d >> 1;
    if (d & 0x1)
        sgk_draw_circle_with_offset(disp, x + r, y + r, r, 0, is_filled, color);
    else
        sgk_draw_circle_with_offset(disp, x + r, y + r, r, -1, is_filled,
                                    color);
}

void sgk_draw_ellipse_section(sgk_display_t *disp, sgk_int_t xc, sgk_int_t yc,
                              sgk_int_t rx, sgk_int_t ry, sgk_color_t color) {
    sgk_int_t x, y, err, rxrx2, ryry2, xchg, ychg, stopx, stopy;
    rxrx2 = (rx * rx) << 1;
    ryry2 = (ry * ry) << 1;
    x = rx;
    y = 0;
    xchg = (1 - rx - rx) * (ryry2 >> 1);
    ychg = rxrx2 >> 1;
    err = 0;
    stopx = ryry2 * rx;
    stopy = 0;
    while (1) {
        ++y;
        stopy += rxrx2;
        err += ychg;
        ychg += rxrx2;
        if (2 * err + xchg > 0) {
            --x;
            stopx -= ryry2;
            err += xchg;
            xchg += ryry2;
        }
        if (stopx <= stopy)
            break;
        sgk_draw_point(disp, xc + x, yc + y, color); // 1
        sgk_draw_point(disp, xc - x, yc + y, color); // 4
        sgk_draw_point(disp, xc - x, yc - y, color); // 5
        sgk_draw_point(disp, xc + x, yc - y, color); // 8
    }
    x = 0;
    y = ry;
    ychg = (1 - ry - ry) * (rxrx2 >> 1);
    xchg = ryry2 >> 1;
    err = 0;
    stopy = rxrx2 * ry;
    stopx = 0;
    while (1) {
        ++x;
        stopx += ryry2;
        err += xchg;
        xchg += ryry2;
        if (2 * err + ychg > 0) {
            --y;
            stopy -= rxrx2;
            err += ychg;
            ychg += rxrx2;
        }
        if (stopx >= stopy)
            break;
        sgk_draw_point(disp, xc + x, yc + y, color); // 2
        sgk_draw_point(disp, xc - x, yc + y, color); // 3
        sgk_draw_point(disp, xc - x, yc - y, color); // 6
        sgk_draw_point(disp, xc + x, yc - y, color); // 7
    }
    if (stopx == stopy) {
        sgk_draw_point(disp, xc + x, yc + y, color); // 1, 2
        sgk_draw_point(disp, xc - x, yc + y, color); // 3, 4
        sgk_draw_point(disp, xc - x, yc - y, color); // 5, 6
        sgk_draw_point(disp, xc + x, yc - y, color); // 7, 8
    }
}

void sgk_draw_filled_ellipse_section(sgk_display_t *disp, sgk_int_t xc,
                                     sgk_int_t yc, sgk_int_t rx, sgk_int_t ry,
                                     sgk_color_t color) {
    sgk_int_t x = 0, y = ry, d1, d2;
    sgk_int_t rx_2 = rx * rx;
    sgk_int_t ry_2 = ry * ry;
    d1 = 4 * ry_2 + rx_2 * (1 - 4 * ry);
    while (2 * ry_2 * (x + 1) < rx_2 * (2 * y - 1)) {
        if (d1 <= 0) {
            d1 += 4 * ry_2 * (2 * x + 3);
            ++x;
            sgk_draw_point(disp, xc + x, yc + y, color);
            sgk_draw_point(disp, xc + x, yc - y, color);
            sgk_draw_point(disp, xc - x, yc + y, color);
            sgk_draw_point(disp, xc - x, yc - y, color);
        } else {
            d1 += 4 * (ry_2 * (2 * x + 3) + rx_2 * (-2 * y + 2));
            ++x;
            --y;
            sgk_draw_hline(disp, xc + 1, yc + y, x, color);
            sgk_draw_hline(disp, xc + 1, yc - y, x, color);
            sgk_draw_hline(disp, xc - x, yc + y, x, color);
            sgk_draw_hline(disp, xc - x, yc - y, x, color);
        }
    }
    d2 = ry_2 * (2 * x + 1) * (2 * x + 1) +
         4 * (rx_2 * (y - 1) * (y - 1) - rx_2 * ry_2);
    while (y > 0) {
        if (d2 <= 0) {
            d2 += 4 * (ry_2 * (2 * x + 2) + rx_2 * (-2 * y + 3));
            ++x;
            --y;
        } else {
            d2 += 4 * (rx_2 * (-2 * y + 3));
            --y;
        }
        sgk_draw_hline(disp, xc + 1, yc + y, x, color);
        sgk_draw_hline(disp, xc + 1, yc - y, x, color);
        sgk_draw_hline(disp, xc - x, yc + y, x, color);
        sgk_draw_hline(disp, xc - x, yc - y, x, color);
    }
}

void sgk_draw_ellipse(sgk_display_t *disp, sgk_int_t xc, sgk_int_t yc,
                      sgk_int_t rx, sgk_int_t ry, sgk_int_t is_filled,
                      sgk_color_t color) {
    if (rx < 0)
        rx = -rx;
    if (ry < 0)
        ry = -ry;
    sgk_logical_offset(xc, yc);
    if (!sgk_area_intersects(&disp->clip_area, xc - rx, yc - ry, xc + rx,
                             yc + ry))
        return;
    xc -= disp->logical_x;
    yc -= disp->logical_y;
    if (is_filled == 0 && rx > 0 && ry > 0) {
        sgk_draw_point(disp, xc + rx, yc, color); // 1, 2
        sgk_draw_point(disp, xc, yc + ry, color); // 3, 4
        sgk_draw_point(disp, xc - rx, yc, color); // 5, 6
        sgk_draw_point(disp, xc, yc - ry, color); // 7, 8
        sgk_draw_ellipse_section(disp, xc, yc, rx, ry, color);
    } else {
        sgk_draw_point(disp, xc, yc, color);          // (xc, yc)
        sgk_draw_hline(disp, xc + 1, yc, rx, color);  // 8, 1
        sgk_draw_vline(disp, xc, yc + 1, ry, color);  // 2, 3
        sgk_draw_hline(disp, xc - 1, yc, -rx, color); // 4, 5
        sgk_draw_vline(disp, xc, yc - 1, -ry, color); // 6, 7
        sgk_draw_filled_ellipse_section(disp, xc, yc, rx, ry, color);
    }
}
