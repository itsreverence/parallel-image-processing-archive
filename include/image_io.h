#pragma once
#include <vector>

/**
 * Image data structure
 */
struct Image {
    int width = 0; // Image width in pixels
    int height = 0; // Image height in pixels
    int channels = 0; // Image channels count
    std::vector<unsigned char> pixels; // Image pixels
};

/**
 * Loads a given RGB image file
 * @param filename The file name of the image
 * @return The loaded image object
 */
Image loadImage(const char* filename);

/**
 * Loads a given single channel image file
 * @param filename The file name of the image
 * @return The loaded image object
 */
Image loadSingleChannelImage(const char* filename);

/**
 * Saves an image to a file
 * @param image The image to save
 * @param filename The file name for the image
 * @param output_directory The directory to save the image in
 * @return The result of the save operation
 */
bool saveImage(const Image &image, const char* filename, const char* output_directory);
