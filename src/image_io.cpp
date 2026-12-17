#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image.h"
#include "stb_image_write.h"
#include "image_io.h"
#include <filesystem>
#include <string>

namespace fs = std::filesystem;

/**
 * Loads a given RGB image file
 * @param filename The file name of the image
 * @return The loaded image object
 */
Image loadImage(const char* filename) {
    // Load the image data
    int height = 0;
    int width = 0;
    int channels = 0;
    unsigned char* data = stbi_load(filename, &width, &height, &channels, 3);
    if (!data) {
        return Image();
    }

    // Create the image object
    Image image;
    image.width = width;
    image.height = height;
    image.channels = 3;
    image.pixels = std::vector<unsigned char>(data, data + width * height * 3);
    stbi_image_free(data);
    return image;
}

/**
 * Loads a given single channel image file
 * @param filename The file name of the image
 * @return The loaded image object
 */
Image loadSingleChannelImage(const char* filename) {
    // Load the image data
    int height = 0;
    int width = 0;
    int channels = 0;
    unsigned char* data = stbi_load(filename, &width, &height, &channels, 1);
    if (!data) {
        return Image();
    }

    // Create the image object
    Image image;
    image.width = width;
    image.height = height;
    image.channels = 1;
    image.pixels = std::vector<unsigned char>(data, data + width * height);
    stbi_image_free(data);
    return image;
}

/**
 * Saves an image to a file
 * @param image The image to save
 * @param filename The file name for the image
 * @param output_directory The directory to save the image in
 * @return The result of the save operation
 */
bool saveImage(const Image &image, const char* filename, const char* output_directory) {
    try {
        // Create the output folder if it doesn't exist
        if (!fs::is_directory(output_directory) || !fs::exists(output_directory)) {
            fs::create_directories(output_directory);
        }
    
        // Write the image to the output folder
        std::string new_filename = std::string(output_directory) + "/" + std::string(filename);
        return stbi_write_png(new_filename.c_str(), image.width, image.height, image.channels, image.pixels.data(), image.width * image.channels);
    } catch (...) {
        return false;
    }
    
}