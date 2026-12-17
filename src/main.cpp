#include <iostream>
#include <chrono>
#include <string>
#include "image_io.h"
#include "filters.h"

/**
 * Driver function
 * @param argc The number of arguments
 * @param argv The arguments
 * @return The exit status
 */
int main(int argc, char** argv) {
    // Ensure the arguments are provided and set default if the output directory is not provided
    const char* output_directory;
    if (argc == 3) {
        output_directory = "output/";
    } else if (argc != 4) {
        std::cerr << "Usage: " << argv[0] << " <image_path> <mode> [output_directory]\n";
        return 1;
    }

    // Load the image
    const char* image_path = argv[1];
    Image image = loadImage(image_path);
    if(image.pixels.empty()) {
        std::cerr << "Failed to load image: " << image_path << "\n";
        return 1;
    }

    // Determine the mode
    const char* mode = argv[2];
    std::string mode_str = std::string(mode);
    if (mode_str != "all" && mode_str != "edges" && mode_str != "blur" && mode_str != "grey") {
        std::cerr << "Invalid mode: " << mode << "\n";
        std::cerr << "Valid modes: all, edges, blur, grey\n";
        std::cerr << "Note: The edges and blur mode both apply the greyscale filter as well\n";
        return 1;
    }

    // Set the output directory if provided
    if (argc == 4) {
        output_directory = argv[3];
    }

    // Apply the greyscale filter
    auto greyscaleStart = std::chrono::steady_clock::now();
    Image greyscaleImage = applyGreyscale(image);
    auto greyscaleEnd = std::chrono::steady_clock::now();
    std::chrono::duration<double> greyscaleDuration = greyscaleEnd - greyscaleStart;
    std::cout << "Greyscale duration: " << greyscaleDuration.count() << " seconds\n";
    if(greyscaleImage.pixels.empty()) {
        std::cerr << "Failed to apply greyscale: " << image_path << "\n";
        return 1;
    }

    // Save the greyscale image
    if (!saveImage(greyscaleImage, "greyscale.png", output_directory)) {
        std::cerr << "Failed to save greyscale image: " << image_path << "\n";
        return 1;
    }

    Image gaussianBlurImage;
    std::chrono::duration<double> gaussianBlurDuration;
    if (mode_str == "all" || mode_str == "blur") {
        // Apply the Gaussian blur filter
        auto gaussianBlurStart = std::chrono::steady_clock::now();
        gaussianBlurImage = applyGaussianBlur(greyscaleImage);
        auto gaussianBlurEnd = std::chrono::steady_clock::now();
        gaussianBlurDuration = gaussianBlurEnd - gaussianBlurStart;
        std::cout << "Gaussian blur duration: " << gaussianBlurDuration.count() << " seconds\n";
        if(gaussianBlurImage.pixels.empty()) {
            std::cerr << "Failed to apply Gaussian blur: " << image_path << "\n";
            return 1;
        }

        // Save the Gaussian blur image
        if (!saveImage(gaussianBlurImage, "gaussian_blur.png", output_directory)) {
            std::cerr << "Failed to save Gaussian blur image: " << image_path << "\n";
            return 1;
        }
    }

    Image sobelEdgeDetectionImage;
    std::chrono::duration<double> sobelEdgeDetectionDuration;
    if (mode_str == "all" || mode_str == "edges") {
        // Apply the Sobel edge detection filter
        auto sobelEdgeDetectionStart = std::chrono::steady_clock::now();
        mode_str == "all" ? sobelEdgeDetectionImage = applySobelEdgeDetection(gaussianBlurImage) : sobelEdgeDetectionImage = applySobelEdgeDetection(greyscaleImage);
        auto sobelEdgeDetectionEnd = std::chrono::steady_clock::now();
        sobelEdgeDetectionDuration = sobelEdgeDetectionEnd - sobelEdgeDetectionStart;
        std::cout << "Sobel edge detection duration: " << sobelEdgeDetectionDuration.count() << " seconds\n";
        if(sobelEdgeDetectionImage.pixels.empty()) {
            std::cerr << "Failed to apply Sobel edge detection: " << image_path << "\n";
            return 1;
        }

        // Save the Sobel edge detection image
        if (!saveImage(sobelEdgeDetectionImage, "sobel_edge_detection.png", output_directory)) {
            std::cerr << "Failed to save Sobel edge detection image: " << image_path << "\n";
            return 1;
        }
    }

    // Print the total duration of the operations
    if (mode_str == "all") {
        std::chrono::duration<double> totalDuration = greyscaleDuration + gaussianBlurDuration + sobelEdgeDetectionDuration;
        std::cout << "Total duration of operations: " << totalDuration.count() << " seconds\n";
    } else if (mode_str == "edges") {
        std::chrono::duration<double> totalDuration = greyscaleDuration + sobelEdgeDetectionDuration;
        std::cout << "Total duration of operations: " << totalDuration.count() << " seconds\n";
    } else if (mode_str == "blur") {
        std::chrono::duration<double> totalDuration = greyscaleDuration + gaussianBlurDuration;
        std::cout << "Total duration of operations: " << totalDuration.count() << " seconds\n";
    } else if (mode_str == "grey") {
        std::cout << "Total duration of operations: " << greyscaleDuration.count() << " seconds\n";
    }

    return 0;
}