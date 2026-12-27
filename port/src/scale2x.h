/* Scale2x (Andrea Mazzoleni's rule): a picture twice its size with the
 * corners of its pixels rounded off. */
#ifndef SCALE2X_H
#define SCALE2X_H

#include <stdint.h>

/* Row `row` of a picture w wide, with the rows above and below it (itself
 * at the edges), as two rows of 2 * w pixels in the colours of rgb. */
void scale2x_row(const uint8_t *above, const uint8_t *row, const uint8_t *below, int w, const uint32_t rgb[256],
                 uint32_t *out0, uint32_t *out1);

#endif
