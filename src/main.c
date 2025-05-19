#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "argparser.h"
#include "energy.h"
#include "image.h"
#include "indexing.h"
#include "util.h"

/**
 * Compute the brightness and print the statistics of @p `img`,
 * i.e. width, height & brightness.
 */

void statistics(struct image* img) {
    unsigned int width = img->w;  // pointer to width
    unsigned height = img->h;     // pointer to height
    int brightness = image_brightness(img);

    printf("width: %u\n", width);
    printf("height: %u\n", height);
    printf("brightness: %u\n", brightness);
}

/**
 * Find & print the minimal path of @p `img`.
 */
void find_print_min_path(struct image* img) {
    int w = img->w;
    int h = img->h;

    uint32_t* energy = malloc(w * h * sizeof(uint32_t));
    uint32_t* seam = malloc(h * sizeof(uint32_t));

    calculate_energy(energy, img, w);
    int min_x = calculate_min_energy_column(energy, w, w, h);
    calculate_optimal_path(energy, w, w, h, min_x, seam);

    for (int y = 0; y < h; y++) {
        printf("%u\n", seam[y]);
    }

    free(energy);
    free(seam);
}

/**
 * Find & carve out @p `n` minimal paths in @p `img`.
 * The image size stays the same, instead for every carved out path there is a
 * column of black pixels appended to the right.
 */
void find_and_carve_path(struct image* const img, int n) {
    int height = img->h;
    int width = img->w;
    // we start the seam carving and keep the limit 'n' which is given.

    for (int z = 0; z < n; z++) {
        // we will allocate memory to energy and seam arrays.

        uint32_t* energy = malloc(width * height * sizeof(uint32_t));
        uint32_t* seam = malloc(height * sizeof(uint32_t));

        // we now move on to calculate the total energy.
        calculate_energy(energy, img, width);

        // we now find the x co ordinate with the lowest energy.
        int smallest_x =
            calculate_min_energy_column(energy, img->w, width, height);

        // now we find the optimal path.
        calculate_optimal_path(energy, img->w, width, height, smallest_x, seam);

        // we now remove the pixels and shift the remaining to the left.
        carve_path(img, width, seam);

        --width;

        free(energy);
        free(seam);
    }
    image_write_to_file(img, "out.ppm");
}

/**
 * Parse the arguments and call the appropriate functions as specified by the
 * arguments.
 */
int main(int const argc, char** const argv) {
    // DO NOT EDIT
    bool show_min_path = false;
    bool show_statistics = false;
    int n_steps = -1;

    char const* const filename =
        parse_arguments(argc, argv, &show_min_path, &show_statistics, &n_steps);
    if (!filename) return EXIT_FAILURE;

    struct image* img = image_read_from_file(filename);

    if (show_statistics) {
        statistics(img);
        image_destroy(img);
        return EXIT_SUCCESS;
    }

    if (show_min_path) {
        find_print_min_path(img);
    } else {
        if (n_steps < 0 || n_steps > img->w) n_steps = img->w;

        find_and_carve_path(img, n_steps);
    }

    image_destroy(img);
    return EXIT_SUCCESS;
}
