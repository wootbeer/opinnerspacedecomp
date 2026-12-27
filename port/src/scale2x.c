#include "scale2x.h"

/* Each pixel's four quarters: a quarter takes the colour of the two
 * neighbours at its corner when they are alike and the pixel is not
 * inside a line or an edge. */
void scale2x_row(const uint8_t *above, const uint8_t *row, const uint8_t *below, int w, const uint32_t rgb[256],
                 uint32_t *out0, uint32_t *out1)
{
    int x;

    for (x = 0; x < w; x++) {
        uint8_t up = above[x], down = below[x], here = row[x];
        uint8_t left = x ? row[x - 1] : here, right = x + 1 < w ? row[x + 1] : here;
        int corner = up != down && left != right;

        out0[2 * x] = rgb[corner && left == up ? left : here];
        out0[2 * x + 1] = rgb[corner && up == right ? right : here];
        out1[2 * x] = rgb[corner && left == down ? left : here];
        out1[2 * x + 1] = rgb[corner && down == right ? right : here];
    }
}
