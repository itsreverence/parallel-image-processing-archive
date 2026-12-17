#include "filters.h"
#ifdef _OPENMP
#include <omp.h>
#endif
#include <cmath>
#include <algorithm>

using namespace std;
/**
 * Converts an RGB image to greyscale
 * @param image The image to convert
 * @return The converted image
 */
Image applyGreyscale(const Image &image) {
    Image greyscaleImage;
    greyscaleImage.width = image.width;
    greyscaleImage.height = image.height;
    greyscaleImage.channels = 1;
    greyscaleImage.pixels = std::vector<unsigned char>(image.width * image.height);

    for (int i = 0; i < image.width * image.height; i++) {
        greyscaleImage.pixels[i] = std::round(0.299 * image.pixels[i * 3] + 0.587 * image.pixels[i * 3 + 1] + 0.114 * image.pixels[i * 3 + 2]);
    }

    return greyscaleImage;
}

/**
 * Converts an RGB image to greyscale using OpenMP in parallel
 * @param image The image to convert
 * @return The converted image
 */
Image applyGreyscaleParallel(const Image &image) {
    Image greyscaleImage;
    greyscaleImage.width = image.width;
    greyscaleImage.height = image.height;
    greyscaleImage.channels = 1;
    greyscaleImage.pixels = std::vector<unsigned char>(image.width * image.height);

    #pragma omp parallel for
    for (int i = 0; i < image.width * image.height; i++) {
        greyscaleImage.pixels[i] = std::round(0.299 * image.pixels[i * 3] + 0.587 * image.pixels[i * 3 + 1] + 0.114 * image.pixels[i * 3 + 2]);
    }

    return greyscaleImage;
}

/**
 * Applies a Gaussian blur to an image
 * @param image The image to blur
 * @return The blurred image
 */
Image applyGaussianBlur(const Image &image) {
    // Create the blurred image object
    Image blurredImage;
    blurredImage.width = image.width;
    blurredImage.height = image.height;
    blurredImage.channels = 1;
    blurredImage.pixels = std::vector<unsigned char>(image.width * image.height);

    // Loop through the image pixels
    for (int i = 0; i < image.width * image.height; i++) {
        int currentRow = i / image.width;
        int currentCol = i % image.width;
        // If the pixel is on the edge, set it to the original pixel
        if (currentRow == 0 || currentRow == image.height - 1 || currentCol == 0 || currentCol == image.width - 1) {
            blurredImage.pixels[i] = image.pixels[i];
        } else {
            // Apply the kernel to the pixels
            int topLeft = image.pixels[i - image.width - 1] * 1;
            int top = image.pixels[i - image.width] * 2;
            int topRight = image.pixels[i - image.width + 1] * 1;
            int left = image.pixels[i - 1] * 2;
            int center = image.pixels[i] * 4;
            int right = image.pixels[i + 1] * 2;
            int bottomLeft = image.pixels[i + image.width - 1] * 1;
            int bottom = image.pixels[i + image.width] * 2;
            int bottomRight = image.pixels[i + image.width + 1] * 1;

            // Calculate the sum then average which is the new pixel value
            int sum = topLeft + top + topRight + left + center + right + bottomLeft + bottom + bottomRight;
            int average = std::round(sum / 16.0);
            blurredImage.pixels[i] = average;
        }
    }

    return blurredImage;
}

/**
* Applies a Gaussian blur to an image slice using openMP and halo border rows
* @param image the local greyscale image slice
* @param top_halo_row halo row recieved from top neighbor
* @param bottom_halo_row halo row recieved from bottom neighbor
* @param rank current MPI process rank 
* @param nproc Total number of MPI processes
* @return the blurred local image slice
*/
Image applyGaussianBlurParallel(const Image &image, const std::vector<unsigned char> &top_halo_row, const std::vector<unsigned char> &bottom_halo_row, int rank, int nproc) {
    // Create a new empty Image for output, and set its height and width to the same as the original
    Image blurredImage;
    blurredImage.width = image.width;
    blurredImage.height = image.height;
    // Only 1 byte per pixel is needed
    blurredImage.channels = 1;
    // Allocate memory for the whole image
    blurredImage.pixels = vector<unsigned char>(image.width * image.height);

    int width = image.width;
    int height = image.height;

    #pragma omp parallel for
    for (int r = 0; r < height; ++r){
        for (int c = 0; c < width; ++c){
            // Get index by multipliying rows by the width plus the columns
            int idx = r * width + c;

            // Global image border: check if the pixels are on the border because the edge shouldnt be blurred
            bool is_global_top = (rank == 0 && r == 0);
            bool is_global_bottom = (rank == nproc - 1 && r == height - 1);
            bool is_global_left = (c==0);
            bool is_global_right = (c == width - 1);

            // If the pixel is on the edge, just add it without blurring
            if(is_global_top || is_global_bottom || is_global_left || is_global_right) {
                blurredImage.pixels[idx] = image.pixels[idx];
                // Go to next pixel
                continue;
            }

            // Top neighbor pixel values 
            int topLeft, top, topRight;
            if(r == 0){
                // If the row is the first row, look at the shared neighbor row above
                topLeft = top_halo_row[c - 1];
                top = top_halo_row[c];
                topRight = top_halo_row[c + 1];
            } else {
                // If the row is not the first, look at your own image data
                topLeft = image.pixels[(r -1) * width + (c - 1)];
                top = image.pixels[(r - 1) * width + c];
                topRight = image.pixels[(r - 1) * width + (c + 1)];
            }

            int left = image.pixels[r * width + (c - 1)];
            int center = image.pixels[r * width + c];
            int right = image.pixels[r * width + (c + 1)];

            // Bottom neightbor values
            int bottomLeft, bottom, bottomRight;
            // If we are at the last row, check the neighboring bottom row
            if (r == height - 1){
                bottomLeft = bottom_halo_row[c -1];
                bottom = bottom_halo_row[c];
                bottomRight = bottom_halo_row[c + 1];
            }else{
                bottomLeft = image.pixels[(r + 1) * width + (c - 1)];
                bottom = image.pixels[(r + 1) * width + (c)];
                bottomRight = image.pixels[(r + 1) * width + (c + 1)];
            }

            int sum = topLeft * 1 + top * 2 + topRight * 1 + left * 2 + center *4
                + right * 2 + bottomLeft * 1 + bottom * 2 + bottomRight * 1;

            // Divide sum but total of multiplier to normalize 
            blurredImage.pixels[idx] = round(sum / 16.0);
        }
    }

    return blurredImage;
}
                                

/**
 * Applies a Sobel edge detection to an image
 * @param image The image to edge detect
 * @return The edge detected image
 */
Image applySobelEdgeDetection(const Image &image) {
    // Create the edge detected image object
    Image edgeDetectedImage;
    edgeDetectedImage.width = image.width;
    edgeDetectedImage.height = image.height;
    edgeDetectedImage.channels = 1;
    edgeDetectedImage.pixels = std::vector<unsigned char>(image.width * image.height);

    // Loop through the image pixels
    for (int i = 0; i < image.width * image.height; i++) {
        int currentRow = i / image.width;
        int currentCol = i % image.width;
        // If the pixel is on the edge, set it to 0
        if (currentRow == 0 || currentRow == image.height - 1 || currentCol == 0 || currentCol == image.width - 1) {
            edgeDetectedImage.pixels[i] = 0;
        } else {
            // Apply the kernel to the pixels
            int topLeft = image.pixels[i - image.width - 1];
            int top = image.pixels[i - image.width];
            int topRight = image.pixels[i - image.width + 1];
            int left = image.pixels[i - 1];
            int center = image.pixels[i];
            int right = image.pixels[i + 1];
            int bottomLeft = image.pixels[i + image.width - 1];
            int bottom = image.pixels[i + image.width];
            int bottomRight = image.pixels[i + image.width + 1];

            // Calculate the horizontal and vertical components
            int horizontal = topLeft * -1 + top * 0 + topRight * 1 + left * -2 + center * 0 + right * 2 + bottomLeft * -1 + bottom * 0 + bottomRight * 1;
            int vertical = topLeft * -1 + top * -2 + topRight * -1 + left * 0 + center * 0 + right * 0 + bottomLeft * 1 + bottom * 2 + bottomRight * 1;

            // Calculate the magnitude of the gradient which is the new pixel value
            int magnitude = std::round(std::sqrt(horizontal * horizontal + vertical * vertical));
            edgeDetectedImage.pixels[i] = std::min(255, magnitude);
        }
    }

    return edgeDetectedImage;
}

/**
* Applies Sobel edge detection on an image slice using OpenMP and halo border rows
* @param image The local image slice
* @param top_halo_row Halo row received from top neighbor
* @param bottom_halo_row Halo row received from bottom neighbor
* @param rank Current MPI process rank 
* @param nproc Total number of MPI processes with rows
* @return The edge highlighted local image slice
*/
Image applySobelEdgeDetectionParallel(const Image &image, const std::vector<unsigned char> &top_halo_row, const std::vector<unsigned char> &bottom_halo_row, int rank, int nproc) {
    // Create the output image with the same dimensions
    Image edgeDetectedImage;
    edgeDetectedImage.width = image.width;
    edgeDetectedImage.height = image.height;
    edgeDetectedImage.channels = 1;
    edgeDetectedImage.pixels = std::vector<unsigned char>(image.width * image.height);

    int width = image.width;
    int height = image.height;

    #pragma omp parallel for
    for (int r = 0; r < height; ++r) {
        for (int c = 0; c < width; ++c) {
            int idx = r * width + c;

            // Global image border check: only the true edges of the full image
            bool is_global_top = (rank == 0 && r == 0);
            bool is_global_bottom = (rank == nproc - 1 && r == height - 1);
            bool is_global_left = (c == 0);
            bool is_global_right = (c == width - 1);

            // Border pixels are set to 0 in Sobel
            if (is_global_top || is_global_bottom || is_global_left || is_global_right) {
                edgeDetectedImage.pixels[idx] = 0;
                continue;
            }

            // Top neighbors: use the halo row if we're on the first local row
            int topLeft, top, topRight;
            if (r == 0) {
                topLeft = top_halo_row[c - 1];
                top = top_halo_row[c];
                topRight = top_halo_row[c + 1];
            } else {
                topLeft = image.pixels[(r - 1) * width + (c - 1)];
                top = image.pixels[(r - 1) * width + c];
                topRight = image.pixels[(r - 1) * width + (c + 1)];
            }

            // Middle row is always local
            int left = image.pixels[r * width + (c - 1)];
            int right = image.pixels[r * width + (c + 1)];

            // Bottom neighbors: use the halo row if we're on the last local row
            int bottomLeft, bottom, bottomRight;
            if (r == height - 1) {
                bottomLeft = bottom_halo_row[c - 1];
                bottom = bottom_halo_row[c];
                bottomRight = bottom_halo_row[c + 1];
            } else {
                bottomLeft = image.pixels[(r + 1) * width + (c - 1)];
                bottom = image.pixels[(r + 1) * width + c];
                bottomRight = image.pixels[(r + 1) * width + (c + 1)];
            }

            // Sobel kernels (zero-weight terms omitted)
            int horizontal = -topLeft + topRight - 2 * left + 2 * right - bottomLeft + bottomRight;
            int vertical = -topLeft - 2 * top - topRight + bottomLeft + 2 * bottom + bottomRight;

            // Gradient magnitude, clamped to 255
            int magnitude = std::round(std::sqrt(horizontal * horizontal + vertical * vertical));
            edgeDetectedImage.pixels[idx] = std::min(255, magnitude);
        }
    }

    return edgeDetectedImage;
}
