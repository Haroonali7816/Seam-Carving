#include "image.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "indexing.h"
#include "util.h"

/**
 * Initialize the image @p `img` with width @p `w` and height @p `h`.
 */
struct image* image_init(int const w, int const h) {
    // DO NOT EDIT
    struct image* img = malloc(sizeof(struct image));
    img->w = w;
    img->h = h;
    img->pixels = malloc(w * h * sizeof(*img->pixels));
    memset(img->pixels, 0, w * h * sizeof(*img->pixels));
    return img;
}

/**
 * Destroy the image @p `img` by freeing its pixels field and by freeing @p
 * `img` itself. Don't use @p img afterwards.
 */
void image_destroy(struct image* img) {
    free(img->pixels);
    free(img);
}

/**
 * Read an image from the file at @p `filename` in the portable pixmap (P3)
 * format. See http://en.wikipedia.org/wiki/Netpbm_format for details on the
 * file format.
 * @returns the image that was read.
 */
struct image* image_read_from_file(const char* filename) {
    // DO NOT EDIT
    FILE* f = fopen(filename, "r");
    if (f == NULL) exit(EXIT_FAILURE);

    if (fscanf(f, "P3") == EOF) {
        fclose(f);
        exit(EXIT_FAILURE);
    }

    int w, h;
    if (fscanf(f, "%d %d 255 ", &w, &h) == EOF) {
        fclose(f);
        exit(EXIT_FAILURE);
    }
    if (w <= 0 || h <= 0) {
        fclose(f);
        exit(EXIT_FAILURE);
    }

    struct image* img = image_init(w, h);
    struct pixel* pixels = img->pixels;

    for (int y = 0; y < img->h; ++y) {
        unsigned int r, g, b;
        for (int x = 0; x < img->w; ++x, ++pixels) {
            if (fscanf(f, "%u %u %u ", &r, &g, &b) == EOF) {
                image_destroy(img);
                fclose(f);
                exit(EXIT_FAILURE);
            }
            pixels->r = r;
            pixels->g = g;
            pixels->b = b;
        }
    }

    if (fgetc(f) != EOF) {
        image_destroy(img);
        fclose(f);
        exit(EXIT_FAILURE);
    }

    fclose(f);
    return img;
}

/**
 * Write the image @p `img` to file at @p `filename` in the portable pixmap (P3)
 * format. See http://en.wikipedia.org/wiki/Netpbm_format for details on the
 * file format.
 */
void image_write_to_file(struct image* img, const char* filename) {
    // we start by opening  the file in the write mode.
    FILE* f = fopen(filename, "w");

    // we start by writing the header of the file. P3

    fprintf(f, "P3\n");

    // we then print the width and height of the image.
    fprintf(f, "%u %u\n", img->w, img->h);

    // then we print the number 255.
    fprintf(f, "255\n");

    // now we print the red,blue and green pixels.

    for (int y = 0; y < img->h; y++) {
        for (int x = 0; x < img->w; x++) {
            struct pixel p = img->pixels[yx_index(y, x, img->w)];

            fprintf(f, "%u %u %u", p.r, p.g, p.b);
        }

        // now we end the row and print the last line.
        fprintf(f, "\n");
    }
    fclose(f);
}

/**
 * Compute the brightness of the image @p `img`.
 */
uint8_t image_brightness(struct image* img) {
    unsigned width = img->w;
    unsigned height = img->h;
    unsigned long total_brightness = 0;

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            struct pixel px = img->pixels[yx_index(y, x, width)];
            unsigned int brightness = (px.r + px.b + px.g) / 3;
            total_brightness += brightness;
        }
    }
    return total_brightness / (width * height);
}

/**
 * Carve out the path @p `seam` from the image @p `img`,
 * where only the @p `w` left columns are considered.
 * Move all pixels right of it one to the left and fill the rightmost row with
 * black (0,0,0). Columns with index >= `w` are not considered as part of the
 * image.
 */
void carve_path(struct image* const img, int const w,
                uint32_t const* const seam) {
    int height = img->h;
    int width = img->w;

    for (int y = 0; y < height; y++) {
        int p_remove = seam[y];  // we get the x-coordinate of the pixel to be
                                 // removed from this column.

        // Now we move to task 2 of this part which is moving every pixel to
        // left.
        for (int x = p_remove; x < w - 1; x++) {
            img->pixels[yx_index(y, x, width)] =
                img->pixels[yx_index(y, x + 1, width)];
        }
        // finally we move to the last task of this part which is to set the
        // last column as black pixels.

        struct pixel* end_pixel = &img->pixels[yx_index(y, w - 1, width)];

        end_pixel->r = 0;
        end_pixel->b = 0;
        end_pixel->g = 0;
    }
}
