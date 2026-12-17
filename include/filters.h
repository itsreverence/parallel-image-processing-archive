#pragma once
#include "image_io.h"
#include <vector>

/**
 * Converts an RGB image to greyscale
 * @param image The image to convert
 * @return The converted image
 */
Image applyGreyscale(const Image &image);

/**
 * Converts an RGB image to greyscale using OpenMP in parallel
 * @param image The image to convert
 * @return The converted image
 */
Image applyGreyscaleParallel(const Image &image);

/**
 * Applies a Gaussian blur to an image
 * @param image The image to blur
 * @return The blurred image
 */
Image applyGaussianBlur(const Image &image);

/**
 * Applies a Sobel edge detection to an image
 * @param image The image to edge detect
 * @return The edge detected image
 */
Image applySobelEdgeDetection(const Image &image);

/**
* Applies a Gaussian blur to an image slice using OpenMP and halo border rows
* @param image The local greyscale image slice
* @param top_halo_row Halo row received from top neighbor
* @param bottom_halo_row Halo row received from bottom neighbor
* @param rank Current MPI process rank 
* @param nproc Total number of MPI processes with rows
* @return the blurred local image slice
*/
Image applyGaussianBlurParallel(const Image &image, const std::vector<unsigned char> &top_halo_row,
                                const std::vector<unsigned char> &bottom_halo_row, int rank, int nproc);

/**
* Applies Sobel edge detection on an image slice using OpenMP and halo border rows
* @param image The local image slice
* @param top_halo_row Halo row received from top neighbor
* @param bottom_halo_row Halo row received from bottom neighbor
* @param rank Current MPI process rank 
* @param nproc Total number of MPI processes with rows
* @return the edge highlighted local image slice
*/
Image applySobelEdgeDetectionParallel(const Image &image, const std::vector<unsigned char> &top_halo_row,
                                const std::vector<unsigned char> &bottom_halo_row, int rank, int nproc);