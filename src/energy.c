#include "energy.h"

#include <stdlib.h>
#include <string.h>

#include "indexing.h"
#include "util.h"

uint32_t max(uint32_t a, uint32_t b) { return a > b ? a : b; }

uint32_t min(uint32_t a, uint32_t b) { return a < b ? a : b; }

/**
 * Calculate the difference of two color values @p a and @p b.
 * The result is the sum of the squares of the differences of the three (red,
 * green and blue) color components.
 * */
inline uint32_t diff_color(struct pixel const a, struct pixel const b) {
    int diff_r = a.r - b.r;
    int diff_b = a.b - b.b;
    int diff_g = a.g - b.g;

    return diff_r * diff_r + diff_b * diff_b + diff_g * diff_g;
}

/**
 * Calculate the total energy at every pixel of the image @p `img`,
 * but only considering columns with index less than @p `w`.
 * To this end, first calculate the local energy and use it to calculate the
 * total energy.
 * @p `energy` is expected to have allocated enough space
 * to represent the energy for every pixel of the whole image @p `img.
 * @p `w` is the width up to (excluding) which column in the image the energy
 * should be calculated. The energy is expected to be stored exactly analogous
 * to the image, i.e. you should be able to access the energy of a pixel with
 * the same array index.
 */
void calculate_energy(uint32_t* const energy, struct image* const img,
                      int const w) {
    int h = img->h;

    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            struct pixel p = img->pixels[yx_index(x, y, w)];
            uint32_t eng = 0;

            if (y > 0) {
                struct pixel top = img->pixels[yx_index(x, y - 1, w)];
                eng += diff_color(p, top);
            }

            if (x > 0) {
                struct pixel left = img->pixels[yx_index(x - 1, y, w)];
                eng += diff_color(p, left);
            }

            energy[yx_index(x, y, w)] = eng;
        }
    }
    for (int y = 1; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            uint32_t min_above = energy[yx_index(x, y - 1, img->w)];

            if (x > 0) {
                uint32_t left = energy[yx_index(x - 1, y - 1, img->w)];
                if (left < min_above) min_above = left;
            }

            if (x < w - 1 &&
                energy[yx_index(x + 1, y - 1, img->w)] < min_above) {
                min_above = energy[yx_index(x + 1, y - 1, img->w)];
            }

            energy[yx_index(x, y, w)] += min_above;
        }
    }
}

/**
 * Calculate the index of the column with the least energy in bottom row.
 * Expects that @p `energy` holds the energy of every pixel of @p `img` up to
 * column (excluding) @p `w`. Columns with index `>= w` are not considered as
 * part of the image.
 * @p `w0` states the width of the energy matrix @p `energy`
 * @p `h` states the height of the energy matrix @p `energy`
 */
int calculate_min_energy_column(uint32_t const* const energy, int const w0,
                                int const w, int const h) {
    int smallest_x = 0;
    uint32_t small_val = energy[yx_index(0, h - 1, w0)];

    for (int x = 1; x < w; ++x) {
        uint32_t val = energy[yx_index(x, h - 1, w0)];
        if (val < small_val) {
            small_val = val;
            smallest_x = x;
        }
    }

    return smallest_x;
}

/**
 * Calculate the optimal path (i.e. least energy), according to the energy
 * entries in @p `energy` up to (excluding) column @p `w`. The path is stored in
 * @p `seam`. Columns with index `>= w` are not considered as part of the image.
 * @p `x` is the index in the bottom row where the seam starts.
 * @p `w0` states the width of the energy matrix @p `energy`
 * @p `h` states the height of the energy matrix @p `energy`
 */
void calculate_optimal_path(uint32_t const* const energy, int const w0,
                            int const w, int const h, int x,
                            uint32_t* const seam) {
    seam[h - 1] = x;
    for (int y = h - 2; y >= 0; --y) {
        int prev_x = seam[y + 1];
        int smallest_x = prev_x;
        uint32_t small_val = energy[yx_index(smallest_x, y, w0)];

        if (prev_x > 0 && energy[yx_index(prev_x - 1, y, w0)] < smallest_x) {
            smallest_x = prev_x - 1;
            small_val = energy[yx_index(smallest_x, y, w0)];
        }

        if (prev_x < w - 1 && energy[yx_index(prev_x + 1, y, w0)] < small_val) {
            smallest_x = prev_x + 1;
        }

        seam[y] = smallest_x;
    }
}
