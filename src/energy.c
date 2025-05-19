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
    // TODO implement (assignment 3.2)
    int diff_r = a.r - b.r;
    int diff_b = a.b - b.b;
    int diff_g = a.g - b.g;
    return diff_r * diff_r + diff_b * diff_b + diff_g * diff_g;
}

/**
 * Calculate the total energy at every pixel of the image @p `img`,
 * but only considering columns with index less than @p `w`.
 * To this end, first calculate the local_energy energy and use it to calculate
 * the total energy.
 * @p `energy` is expected to have allocated enough space
 * to represent the energy for every pixel of the whole image @p `img.
 * @p `w` is the width up to (excluding) which column in the image the energy
 * should be calculated. The energy is expected to be stored exactly analogous
 * to the image, i.e. you should be able to access the energy of a pixel with
 * the same array index.
 */
void calculate_energy(uint32_t* const energy, struct image* const img,
                      int const w) {
    int height = img->h;
    int width = img->w;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < w; x++) {
            uint32_t local_energy = 0;
            int p = yx_index(y, x, width);
            if (x > 0) {
                local_energy += diff_color(
                    img->pixels[p],
                    img->pixels[yx_index(y, x - 1,
                                         width)]);  // case for the left pixel.
            }
            if (y > 0) {
                local_energy += diff_color(
                    img->pixels[p],
                    img->pixels[yx_index(y - 1, x,
                                         width)]);  // case for the top case.
            }
            energy[p] = local_energy;
        }
    }
    for (int y = 1; y < height; y++) {
        for (int x = 0; x < w; x++) {
            int p = yx_index(y, x, width);

            // we start by initializing energy of top pixel as the minimal one.
            uint32_t minimal_val = energy[yx_index(y - 1, x, width)];

            // we then move to the top left pixel and compare the energy with
            // the current minimal value.
            if (x > 0)
                minimal_val =
                    min(minimal_val, energy[yx_index(y - 1, x - 1, width)]);

            // This is my last case where i compare energy with that of top
            // right.
            if (x < w - 1)
                minimal_val =
                    min(minimal_val, energy[yx_index(y - 1, x + 1, width)]);
            // total energy = local energy + minimum value of top 3 pixels.
            energy[p] += minimal_val;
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
    // we initialize by assuming that the smallest x value is at 0.
    int smallest_x = 0;
    // we make a variable small value that finds energy at that x.
    uint32_t small_val = energy[yx_index(h - 1, 0, w0)];

    for (int x = 1; x < w; x++) {  // we now start at x = 1 and start comparing
                                   // energy at that x with current small_val.
        uint32_t val = energy[yx_index(h - 1, x, w0)];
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
    seam[h - 1] = x;  // we initialize by the last row where y = h-1.
    for (int y = h - 2; y >= 0; y--) {  // now we move upwards i.e y = h-2
        int prev_x = seam[y + 1];
        int smallest_x =
            prev_x;  // again we assume that top pixel has the lowest energy.
        uint32_t small_val = energy[yx_index(
            y, smallest_x, w0)];  // a variable that stores the lowest energy.

        if (prev_x > 0) {  // we now come to comparisons. if we are not on
                           // left-most side, we check top left energy_val.
            uint32_t left_val = energy[yx_index(y, prev_x - 1, w0)];
            if (left_val < small_val) {
                small_val =
                    left_val;  // if top-left energy is lower than current
                               // smallest energy value, we update it.
                smallest_x = prev_x - 1;
            }
        }

        if (prev_x < w - 1) {  // if we are not on right-most side, we check top
                               // right energy.
            uint32_t right_val = energy[yx_index(y, prev_x + 1, w0)];
            if (right_val < small_val) {
                small_val =
                    right_val;  // if top-right energy is lower than current
                                // smallest energy value, we update it.
                smallest_x = prev_x + 1;
            }
        }

        seam[y] = smallest_x;
    }
}