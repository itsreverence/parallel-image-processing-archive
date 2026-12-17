#include <iostream>
#include <vector>
#include <cassert>
#include <cstdlib>
#include <filesystem>
#include "image_io.h"
#include "filters.h"

namespace fs = std::filesystem;

/**
 * Driver function
 * @return The exit status
 */
int main() {
    // Create the starting image
    Image image;
    image.width = 5;
    image.height = 5;
    image.channels = 3;
    std::vector<unsigned char> pixels = {0, 0, 0, 255, 0, 0, 0, 255, 0, 0, 0, 255, 255, 255, 255, 20, 40, 60, 40, 60, 80, 60, 80, 100, 80, 100, 120, 100, 120, 140, 200, 100, 50, 50, 100, 150, 100, 50, 200, 150, 200, 50, 50, 150, 200, 30, 30, 30, 60, 60, 60, 90, 90, 90, 120, 120, 120, 150, 150, 150, 255, 255, 0, 0, 255, 255, 255, 0, 255, 10, 20, 30, 240, 180, 120};
    image.pixels = pixels;

    // Save the starting image
    if (!saveImage(image, "5x5_image.png", "output/mpi_test")) {
        std::cerr << "Failed to save image: " << "output/mpi_test/5x5_image.png" << "\n";
        return 1;
    }

    // Remove any prior greyscale testing image
    fs::remove("output/mpi_test/greyscale.png");

    // Remove any prior blur testing image
    fs::remove("output/mpi_test/blur.png");

    // Remove any prior edges testing image
    fs::remove("output/mpi_test/edges.png");


    // Run the parallel grey mode on the image
    int greyResult = std::system(
        "OMP_NUM_THREADS=1 mpiexec -n 1 ./parallel_image_processor output/mpi_test/5x5_image.png grey output/mpi_test"
    );
    assert(greyResult == 0);

    // Check if the parallel grey mode ran successfully
    Image greyImage = loadSingleChannelImage("output/mpi_test/greyscale.png");
    fs::remove("output/mpi_test/greyscale.png");
    assert(greyImage.width == 5);
    assert(greyImage.height == 5);
    assert(greyImage.channels == 1);
    std::vector<unsigned char> expectedGreyPixels = {0, 76, 150, 29, 255, 36, 56, 76, 96, 116, 124, 91, 82, 168, 126, 30, 60, 90, 120, 150, 226, 179, 105, 18, 191};
    assert(greyImage.pixels == expectedGreyPixels);

    // Run the parallel blur mode on the image
    int blurResult = std::system(
        "OMP_NUM_THREADS=1 mpiexec -n 1 ./parallel_image_processor output/mpi_test/5x5_image.png blur output/mpi_test"
    );
    assert(blurResult == 0);

    // Check if the parallel blur mode ran successfully
    Image blurImage = loadSingleChannelImage("output/mpi_test/blur.png");
    fs::remove("output/mpi_test/blur.png");
    fs::remove("output/mpi_test/greyscale.png");
    assert(blurImage.width == 5);
    assert(blurImage.height == 5);
    assert(blurImage.channels == 1);
    std::vector<unsigned char> expectedBlurPixels = {0, 76, 150, 29, 255, 36, 71, 90, 111, 116, 124, 78, 94, 122, 126, 30, 97, 97, 115, 150, 226, 179, 105, 18, 191};
    assert(blurImage.pixels == expectedBlurPixels);

    // Run the parallel edges mode on the image
    int edgesResult = std::system(
        "OMP_NUM_THREADS=1 mpiexec -n 1 ./parallel_image_processor output/mpi_test/5x5_image.png edges output/mpi_test"
    );
    assert(edgesResult == 0);

    // Check if the parallel edges mode ran successfully
    Image edgesImage = loadSingleChannelImage("output/mpi_test/edges.png");
    fs::remove("output/mpi_test/edges.png");
    fs::remove("output/mpi_test/greyscale.png");
    assert(edgesImage.width == 5);
    assert(edgesImage.height == 5);
    assert(edgesImage.channels == 1);
    std::vector<unsigned char> expectedEdgesPixels = {0, 0, 0, 0, 0, 0, 207, 111, 243, 0, 0, 23, 255, 211, 0, 0, 255, 39, 255, 0, 0, 0, 0, 0, 0};
    assert(edgesImage.pixels == expectedEdgesPixels);

    // Run the parallel all mode on the image
    int allResult = std::system(
        "OMP_NUM_THREADS=1 mpiexec -n 1 ./parallel_image_processor output/mpi_test/5x5_image.png all output/mpi_test"
    );
    assert(allResult == 0);

    // Check if the parallel all mode ran successfully
    Image allImage = loadSingleChannelImage("output/mpi_test/edges.png");
    fs::remove("output/mpi_test/edges.png");
    fs::remove("output/mpi_test/blur.png");
    fs::remove("output/mpi_test/greyscale.png");
    assert(allImage.width == 5);
    assert(allImage.height == 5);
    assert(allImage.channels == 1);
    std::vector<unsigned char> expectedAllPixels = {0, 0, 0, 0, 0, 0, 239, 79, 189, 0, 0, 81, 152, 151, 0, 0, 255, 83, 255, 0, 0, 0, 0, 0, 0};
    assert(allImage.pixels == expectedAllPixels);

    // Run the parallel grey mode on the image with three processes
    int threeProcessGreyResult = std::system(
        "OMP_NUM_THREADS=1 mpiexec -n 3 ./parallel_image_processor output/mpi_test/5x5_image.png grey output/mpi_test"
    );
    assert(threeProcessGreyResult == 0);

    // Check if the three process parallel grey mode ran successfully
    Image threeProcessGreyImage = loadSingleChannelImage("output/mpi_test/greyscale.png");
    fs::remove("output/mpi_test/greyscale.png");
    assert(threeProcessGreyImage.width == 5);
    assert(threeProcessGreyImage.height == 5);
    assert(threeProcessGreyImage.channels == 1);
    std::vector<unsigned char> expectedThreeProcessGreyPixels = {0, 76, 150, 29, 255, 36, 56, 76, 96, 116, 124, 91, 82, 168, 126, 30, 60, 90, 120, 150, 226, 179, 105, 18, 191};
    assert(threeProcessGreyImage.pixels == expectedThreeProcessGreyPixels);

    // Run the parallel blur mode on the image with three processes
    int threeProcessBlurResult = std::system(
        "OMP_NUM_THREADS=1 mpiexec -n 3 ./parallel_image_processor output/mpi_test/5x5_image.png blur output/mpi_test"
    );
    assert(threeProcessBlurResult == 0);

    // Check if the three process parallel blur mode ran successfully
    Image threeProcessBlurImage = loadSingleChannelImage("output/mpi_test/blur.png");
    fs::remove("output/mpi_test/blur.png");
    fs::remove("output/mpi_test/greyscale.png");
    assert(threeProcessBlurImage.width == 5);
    assert(threeProcessBlurImage.height == 5);
    assert(threeProcessBlurImage.channels == 1);
    std::vector<unsigned char> expectedThreeProcessBlurPixels = {0, 76, 150, 29, 255, 36, 71, 90, 111, 116, 124, 78, 94, 122, 126, 30, 97, 97, 115, 150, 226, 179, 105, 18, 191};
    assert(threeProcessBlurImage.pixels == expectedThreeProcessBlurPixels);

    // Run the parallel edges mode on the image with three processes
    int threeProcessEdgesResult = std::system(
        "OMP_NUM_THREADS=1 mpiexec -n 3 ./parallel_image_processor output/mpi_test/5x5_image.png edges output/mpi_test"
    );
    assert(threeProcessEdgesResult == 0);

    // Check if the three process parallel edges mode ran successfully
    Image threeProcessEdgesImage = loadSingleChannelImage("output/mpi_test/edges.png");
    fs::remove("output/mpi_test/edges.png");
    fs::remove("output/mpi_test/greyscale.png");
    assert(threeProcessEdgesImage.width == 5);
    assert(threeProcessEdgesImage.height == 5);
    assert(threeProcessEdgesImage.channels == 1);
    std::vector<unsigned char> expectedThreeProcessEdgesPixels = {0, 0, 0, 0, 0, 0, 207, 111, 243, 0, 0, 23, 255, 211, 0, 0, 255, 39, 255, 0, 0, 0, 0, 0, 0};
    assert(threeProcessEdgesImage.pixels == expectedThreeProcessEdgesPixels);

    // Run the parallel all mode on the image with three processes
    int threeProcessAllResult = std::system(
        "OMP_NUM_THREADS=1 mpiexec -n 3 ./parallel_image_processor output/mpi_test/5x5_image.png all output/mpi_test"
    );
    assert(threeProcessAllResult == 0);

    // Check if the three process parallel all mode ran successfully
    Image threeProcessAllImage = loadSingleChannelImage("output/mpi_test/edges.png");
    fs::remove("output/mpi_test/edges.png");
    fs::remove("output/mpi_test/blur.png");
    fs::remove("output/mpi_test/greyscale.png");
    assert(threeProcessAllImage.width == 5);
    assert(threeProcessAllImage.height == 5);
    assert(threeProcessAllImage.channels == 1);
    std::vector<unsigned char> expectedThreeProcessAllPixels = {0, 0, 0, 0, 0, 0, 239, 79, 189, 0, 0, 81, 152, 151, 0, 0, 255, 83, 255, 0, 0, 0, 0, 0, 0};
    assert(threeProcessAllImage.pixels == expectedThreeProcessAllPixels);

    // Run the parallel grey mode on the image with five processes
    int fiveProcessGreyResult = std::system(
        "OMP_NUM_THREADS=1 mpiexec -n 5 ./parallel_image_processor output/mpi_test/5x5_image.png grey output/mpi_test"
    );
    assert(fiveProcessGreyResult == 0);

    // Check if the five process parallel grey mode ran successfully
    Image fiveProcessGreyImage = loadSingleChannelImage("output/mpi_test/greyscale.png");
    fs::remove("output/mpi_test/greyscale.png");
    assert(fiveProcessGreyImage.width == 5);
    assert(fiveProcessGreyImage.height == 5);
    assert(fiveProcessGreyImage.channels == 1);
    std::vector<unsigned char> expectedFiveProcessGreyPixels = {0, 76, 150, 29, 255, 36, 56, 76, 96, 116, 124, 91, 82, 168, 126, 30, 60, 90, 120, 150, 226, 179, 105, 18, 191};
    assert(fiveProcessGreyImage.pixels == expectedFiveProcessGreyPixels);

    // Run the parallel blur mode on the image with five processes
    int fiveProcessBlurResult = std::system(
        "OMP_NUM_THREADS=1 mpiexec -n 5 ./parallel_image_processor output/mpi_test/5x5_image.png blur output/mpi_test"
    );
    assert(fiveProcessBlurResult == 0);

    // Check if the five process parallel blur mode ran successfully
    Image fiveProcessBlurImage = loadSingleChannelImage("output/mpi_test/blur.png");
    fs::remove("output/mpi_test/blur.png");
    fs::remove("output/mpi_test/greyscale.png");
    assert(fiveProcessBlurImage.width == 5);
    assert(fiveProcessBlurImage.height == 5);
    assert(fiveProcessBlurImage.channels == 1);
    std::vector<unsigned char> expectedFiveProcessBlurPixels = {0, 76, 150, 29, 255, 36, 71, 90, 111, 116, 124, 78, 94, 122, 126, 30, 97, 97, 115, 150, 226, 179, 105, 18, 191};
    assert(fiveProcessBlurImage.pixels == expectedFiveProcessBlurPixels);

    // Run the parallel edges mode on the image with five processes
    int fiveProcessEdgesResult = std::system(
        "OMP_NUM_THREADS=1 mpiexec -n 5 ./parallel_image_processor output/mpi_test/5x5_image.png edges output/mpi_test"
    );
    assert(fiveProcessEdgesResult == 0);

    // Check if the five process parallel edges mode ran successfully
    Image fiveProcessEdgesImage = loadSingleChannelImage("output/mpi_test/edges.png");
    fs::remove("output/mpi_test/edges.png");
    fs::remove("output/mpi_test/greyscale.png");
    assert(fiveProcessEdgesImage.width == 5);
    assert(fiveProcessEdgesImage.height == 5);
    assert(fiveProcessEdgesImage.channels == 1);
    std::vector<unsigned char> expectedFiveProcessEdgesPixels = {0, 0, 0, 0, 0, 0, 207, 111, 243, 0, 0, 23, 255, 211, 0, 0, 255, 39, 255, 0, 0, 0, 0, 0, 0};
    assert(fiveProcessEdgesImage.pixels == expectedFiveProcessEdgesPixels);

    // Run the parallel all mode on the image with five processes
    int fiveProcessAllResult = std::system(
        "OMP_NUM_THREADS=1 mpiexec -n 5 ./parallel_image_processor output/mpi_test/5x5_image.png all output/mpi_test"
    );
    assert(fiveProcessAllResult == 0);

    // Check if the five process parallel all mode ran successfully
    Image fiveProcessAllImage = loadSingleChannelImage("output/mpi_test/edges.png");
    fs::remove("output/mpi_test/edges.png");
    fs::remove("output/mpi_test/blur.png");
    fs::remove("output/mpi_test/greyscale.png");
    assert(fiveProcessAllImage.width == 5);
    assert(fiveProcessAllImage.height == 5);
    assert(fiveProcessAllImage.channels == 1);
    std::vector<unsigned char> expectedFiveProcessAllPixels = {0, 0, 0, 0, 0, 0, 239, 79, 189, 0, 0, 81, 152, 151, 0, 0, 255, 83, 255, 0, 0, 0, 0, 0, 0};
    assert(fiveProcessAllImage.pixels == expectedFiveProcessAllPixels);

    // Run the parallel grey mode on the image with six processes
    int sixProcessGreyResult = std::system(
        "OMP_NUM_THREADS=1 mpiexec -n 6 ./parallel_image_processor output/mpi_test/5x5_image.png grey output/mpi_test"
    );
    assert(sixProcessGreyResult == 0);

    // Check if the six process parallel grey mode ran successfully
    Image sixProcessGreyImage = loadSingleChannelImage("output/mpi_test/greyscale.png");
    fs::remove("output/mpi_test/greyscale.png");
    assert(sixProcessGreyImage.width == 5);
    assert(sixProcessGreyImage.height == 5);
    assert(sixProcessGreyImage.channels == 1);
    std::vector<unsigned char> expectedSixProcessGreyPixels = {0, 76, 150, 29, 255, 36, 56, 76, 96, 116, 124, 91, 82, 168, 126, 30, 60, 90, 120, 150, 226, 179, 105, 18, 191};
    assert(sixProcessGreyImage.pixels == expectedSixProcessGreyPixels);

    // Run the parallel blur mode on the image with six processes
    int sixProcessBlurResult = std::system(
        "OMP_NUM_THREADS=1 mpiexec -n 6 ./parallel_image_processor output/mpi_test/5x5_image.png blur output/mpi_test"
    );
    assert(sixProcessBlurResult == 0);

    // Check if the six process parallel blur mode ran successfully
    Image sixProcessBlurImage = loadSingleChannelImage("output/mpi_test/blur.png");
    fs::remove("output/mpi_test/blur.png");
    fs::remove("output/mpi_test/greyscale.png");
    assert(sixProcessBlurImage.width == 5);
    assert(sixProcessBlurImage.height == 5);
    assert(sixProcessBlurImage.channels == 1);
    std::vector<unsigned char> expectedSixProcessBlurPixels = {0, 76, 150, 29, 255, 36, 71, 90, 111, 116, 124, 78, 94, 122, 126, 30, 97, 97, 115, 150, 226, 179, 105, 18, 191};
    assert(sixProcessBlurImage.pixels == expectedSixProcessBlurPixels);

    // Run the parallel edges mode on the image with six processes
    int sixProcessEdgesResult = std::system(
        "OMP_NUM_THREADS=1 mpiexec -n 6 ./parallel_image_processor output/mpi_test/5x5_image.png edges output/mpi_test"
    );
    assert(sixProcessEdgesResult == 0);

    // Check if the six process parallel edges mode ran successfully
    Image sixProcessEdgesImage = loadSingleChannelImage("output/mpi_test/edges.png");
    fs::remove("output/mpi_test/edges.png");
    fs::remove("output/mpi_test/greyscale.png");
    assert(sixProcessEdgesImage.width == 5);
    assert(sixProcessEdgesImage.height == 5);
    assert(sixProcessEdgesImage.channels == 1);
    std::vector<unsigned char> expectedSixProcessEdgesPixels = {0, 0, 0, 0, 0, 0, 207, 111, 243, 0, 0, 23, 255, 211, 0, 0, 255, 39, 255, 0, 0, 0, 0, 0, 0};
    assert(sixProcessEdgesImage.pixels == expectedSixProcessEdgesPixels);

    // Run the parallel all mode on the image with six processes
    int sixProcessAllResult = std::system(
        "OMP_NUM_THREADS=1 mpiexec -n 6 ./parallel_image_processor output/mpi_test/5x5_image.png all output/mpi_test"
    );
    assert(sixProcessAllResult == 0);

    // Check if the six process parallel all mode ran successfully
    Image sixProcessAllImage = loadSingleChannelImage("output/mpi_test/edges.png");
    fs::remove("output/mpi_test/edges.png");
    fs::remove("output/mpi_test/blur.png");
    fs::remove("output/mpi_test/greyscale.png");
    assert(sixProcessAllImage.width == 5);
    assert(sixProcessAllImage.height == 5);
    assert(sixProcessAllImage.channels == 1);
    std::vector<unsigned char> expectedSixProcessAllPixels = {0, 0, 0, 0, 0, 0, 239, 79, 189, 0, 0, 81, 152, 151, 0, 0, 255, 83, 255, 0, 0, 0, 0, 0, 0};
    assert(sixProcessAllImage.pixels == expectedSixProcessAllPixels);
}