#include <vector>
#include <cassert>
#include "image_io.h"
#include "filters.h"

/**
 * Driver function
 * @return The exit status
 */
int main() {
    // Create a tiny three channel image object
    Image tinyThreeChannelImage;
    tinyThreeChannelImage.width = 1;
    tinyThreeChannelImage.height = 1;
    tinyThreeChannelImage.channels = 3;
    std::vector<unsigned char> tinyThreeChannelPixels = {40, 120, 200};
    tinyThreeChannelImage.pixels = tinyThreeChannelPixels;

    // Test the greyscale filter on a tiny image
    Image tinyGreyscaleImage = applyGreyscale(tinyThreeChannelImage);
    assert(tinyGreyscaleImage.width == 1);
    assert(tinyGreyscaleImage.height == 1);
    assert(tinyGreyscaleImage.channels == 1);
    std::vector<unsigned char> expectedTinyGreyscalePixels = {105};
    assert(tinyGreyscaleImage.pixels == expectedTinyGreyscalePixels);

    // Create a tiny single channel image object
    Image tinyImage;
    tinyImage.width = 1;
    tinyImage.height = 1;
    tinyImage.channels = 1;
    std::vector<unsigned char> tinyPixels = {175};
    tinyImage.pixels = tinyPixels;

    // Test the Gaussian blur filter on a tiny image
    Image tinyBlurredImage = applyGaussianBlur(tinyImage);
    assert(tinyBlurredImage.width == 1);
    assert(tinyBlurredImage.height == 1);
    assert(tinyBlurredImage.channels == 1);
    std::vector<unsigned char> expectedTinyBlurredPixels = {175};
    assert(tinyBlurredImage.pixels == expectedTinyBlurredPixels);

    // Test the Sobel edge detection filter on a tiny image
    Image tinyEdgeDetectedImage = applySobelEdgeDetection(tinyImage);
    assert(tinyEdgeDetectedImage.width == 1);
    assert(tinyEdgeDetectedImage.height == 1);
    assert(tinyEdgeDetectedImage.channels == 1);
    std::vector<unsigned char> expectedTinyEdgeDetectedPixels = {0};
    assert(tinyEdgeDetectedImage.pixels == expectedTinyEdgeDetectedPixels);

    // Test the combined Gaussian blur and Sobel edge detection filters on a tiny image
    Image tinyBlurredEdgeDetectedImage = applySobelEdgeDetection(tinyBlurredImage);
    assert(tinyBlurredEdgeDetectedImage.width == 1);
    assert(tinyBlurredEdgeDetectedImage.height == 1);
    assert(tinyBlurredEdgeDetectedImage.channels == 1);
    std::vector<unsigned char> expectedTinyBlurredEdgeDetectedPixels = {0};
    assert(tinyBlurredEdgeDetectedImage.pixels == expectedTinyBlurredEdgeDetectedPixels);

    // Test the combined greyscale and Gaussian blur filters on a tiny image
    Image tinyGreyscaleBlurredImage = applyGaussianBlur(tinyGreyscaleImage);
    assert(tinyGreyscaleBlurredImage.width == 1);
    assert(tinyGreyscaleBlurredImage.height == 1);
    assert(tinyGreyscaleBlurredImage.channels == 1);
    std::vector<unsigned char> expectedTinyGreyscaleBlurredPixels = {105};
    assert(tinyGreyscaleBlurredImage.pixels == expectedTinyGreyscaleBlurredPixels);

    // Test the combined greyscale and Sobel edge detection filters on a tiny image
    Image tinyGreyscaleEdgeDetectedImage = applySobelEdgeDetection(tinyGreyscaleImage);
    assert(tinyGreyscaleEdgeDetectedImage.width == 1);
    assert(tinyGreyscaleEdgeDetectedImage.height == 1);
    assert(tinyGreyscaleEdgeDetectedImage.channels == 1);
    std::vector<unsigned char> expectedTinyGreyscaleEdgeDetectedPixels = {0};
    assert(tinyGreyscaleEdgeDetectedImage.pixels == expectedTinyGreyscaleEdgeDetectedPixels);

    // Test the combined greyscale, Gaussian blur, and Sobel edge detection filters on a tiny image
    Image tinyGreyscaleBlurredEdgeDetectedImage = applySobelEdgeDetection(tinyGreyscaleBlurredImage);
    assert(tinyGreyscaleBlurredEdgeDetectedImage.width == 1);
    assert(tinyGreyscaleBlurredEdgeDetectedImage.height == 1);
    assert(tinyGreyscaleBlurredEdgeDetectedImage.channels == 1);
    std::vector<unsigned char> expectedTinyGreyscaleBlurredEdgeDetectedPixels = {0};
    assert(tinyGreyscaleBlurredEdgeDetectedImage.pixels == expectedTinyGreyscaleBlurredEdgeDetectedPixels);

    // Create a small three channel image object
    Image smallThreeChannelImage;
    smallThreeChannelImage.width = 2;
    smallThreeChannelImage.height = 2;
    smallThreeChannelImage.channels = 3;
    std::vector<unsigned char> smallThreeChannelPixels = {255, 0, 0, 0, 255, 0, 0, 0, 255, 200, 100, 50};
    smallThreeChannelImage.pixels = smallThreeChannelPixels;

    // Test the greyscale filter on a small image
    Image smallGreyscaleImage = applyGreyscale(smallThreeChannelImage);
    assert(smallGreyscaleImage.width == 2);
    assert(smallGreyscaleImage.height == 2);
    assert(smallGreyscaleImage.channels == 1);
    std::vector<unsigned char> expectedSmallGreyscalePixels = {76, 150, 29, 124};
    assert(smallGreyscaleImage.pixels == expectedSmallGreyscalePixels);

    // Create a small single channel image object
    Image smallImage;
    smallImage.width = 2;
    smallImage.height = 2;
    smallImage.channels = 1;
    std::vector<unsigned char> smallPixels = {20, 80, 150, 240};
    smallImage.pixels = smallPixels;

    // Test the Gaussian blur filter on a small image
    Image smallBlurredImage = applyGaussianBlur(smallImage);
    assert(smallBlurredImage.width == 2);
    assert(smallBlurredImage.height == 2);
    assert(smallBlurredImage.channels == 1);
    std::vector<unsigned char> expectedSmallBlurredPixels = {20, 80, 150, 240};
    assert(smallBlurredImage.pixels == expectedSmallBlurredPixels);

    // Test the Sobel edge detection filter on a small image
    Image smallEdgeDetectedImage = applySobelEdgeDetection(smallImage);
    assert(smallEdgeDetectedImage.width == 2);
    assert(smallEdgeDetectedImage.height == 2);
    assert(smallEdgeDetectedImage.channels == 1);
    std::vector<unsigned char> expectedSmallEdgeDetectedPixels = {0, 0, 0, 0};
    assert(smallEdgeDetectedImage.pixels == expectedSmallEdgeDetectedPixels);

    // Test the combined Gaussian blur and Sobel edge detection filters on a small image
    Image smallBlurredEdgeDetectedImage = applySobelEdgeDetection(smallBlurredImage);
    assert(smallBlurredEdgeDetectedImage.width == 2);
    assert(smallBlurredEdgeDetectedImage.height == 2);
    assert(smallBlurredEdgeDetectedImage.channels == 1);
    std::vector<unsigned char> expectedSmallBlurredEdgeDetectedPixels = {0, 0, 0, 0};
    assert(smallBlurredEdgeDetectedImage.pixels == expectedSmallBlurredEdgeDetectedPixels);

    // Test the combined greyscale and Gaussian blur filters on a small image
    Image smallGreyscaleBlurredImage = applyGaussianBlur(smallGreyscaleImage);
    assert(smallGreyscaleBlurredImage.width == 2);
    assert(smallGreyscaleBlurredImage.height == 2);
    assert(smallGreyscaleBlurredImage.channels == 1);
    std::vector<unsigned char> expectedSmallGreyscaleBlurredPixels = {76, 150, 29, 124};
    assert(smallGreyscaleBlurredImage.pixels == expectedSmallGreyscaleBlurredPixels);

    // Test the combined greyscale and Sobel edge detection filters on a small image
    Image smallGreyscaleEdgeDetectedImage = applySobelEdgeDetection(smallGreyscaleImage);
    assert(smallGreyscaleEdgeDetectedImage.width == 2);
    assert(smallGreyscaleEdgeDetectedImage.height == 2);
    assert(smallGreyscaleEdgeDetectedImage.channels == 1);
    std::vector<unsigned char> expectedSmallGreyscaleEdgeDetectedPixels = {0, 0, 0, 0};
    assert(smallGreyscaleEdgeDetectedImage.pixels == expectedSmallGreyscaleEdgeDetectedPixels);

    // Test the combined greyscale, Gaussian blur, and Sobel edge detection filters on a small image
    Image smallGreyscaleBlurredEdgeDetectedImage = applySobelEdgeDetection(smallGreyscaleBlurredImage);
    assert(smallGreyscaleBlurredEdgeDetectedImage.width == 2);
    assert(smallGreyscaleBlurredEdgeDetectedImage.height == 2);
    assert(smallGreyscaleBlurredEdgeDetectedImage.channels == 1);
    std::vector<unsigned char> expectedSmallGreyscaleBlurredEdgeDetectedPixels = {0, 0, 0, 0};
    assert(smallGreyscaleBlurredEdgeDetectedImage.pixels == expectedSmallGreyscaleBlurredEdgeDetectedPixels);

    // Create a three channel image object
    Image threeChannelImage;
    threeChannelImage.width = 3;
    threeChannelImage.height = 3;
    threeChannelImage.channels = 3;
    std::vector<unsigned char> threeChannelPixels = {0, 0, 0, 255, 255, 255, 255, 0, 0, 0, 255, 0, 0, 0, 255, 200, 100, 50, 100, 100, 100, 10, 20, 30, 50, 100, 150};
    threeChannelImage.pixels = threeChannelPixels;

    // Test the greyscale filter
    Image greyscaleImage = applyGreyscale(threeChannelImage);
    assert(greyscaleImage.width == 3);
    assert(greyscaleImage.height == 3);
    assert(greyscaleImage.channels == 1);
    std::vector<unsigned char> expectedGreyscalePixels = {0, 255, 76, 150, 29, 124, 100, 18, 91};
    assert(greyscaleImage.pixels == expectedGreyscalePixels);

    // Create a single channel image object
    Image image;
    image.width = 3;
    image.height = 3;
    image.channels = 1;
    std::vector<unsigned char> pixels = {20, 40, 80, 30, 100, 150, 60, 120, 200};
    image.pixels = pixels;

    // Test the Gaussian blur filter
    Image blurredImage = applyGaussianBlur(image);
    assert(blurredImage.width == 3);
    assert(blurredImage.height == 3);
    assert(blurredImage.channels == 1);
    std::vector<unsigned char> expectedBlurredPixels = {20, 40, 80, 30, 90, 150, 60, 120, 200};
    assert(blurredImage.pixels == expectedBlurredPixels);

    // Test the Sobel edge detection filter
    Image edgeDetectedImage = applySobelEdgeDetection(image);
    assert(edgeDetectedImage.width == 3);
    assert(edgeDetectedImage.height == 3);
    assert(edgeDetectedImage.channels == 1);
    std::vector<unsigned char> expectedEdgeDetectedPixels = {0, 0, 0, 0, 255, 0, 0, 0, 0};
    assert(edgeDetectedImage.pixels == expectedEdgeDetectedPixels);

    // Test the combined Gaussian blur and Sobel edge detection filters
    Image blurredEdgeDetectedImage = applySobelEdgeDetection(blurredImage);
    assert(blurredEdgeDetectedImage.width == 3);
    assert(blurredEdgeDetectedImage.height == 3);
    assert(blurredEdgeDetectedImage.channels == 1);
    std::vector<unsigned char> expectedBlurredEdgeDetectedPixels = {0, 0, 0, 0, 255, 0, 0, 0, 0};
    assert(blurredEdgeDetectedImage.pixels == expectedBlurredEdgeDetectedPixels);

    // Test the combined greyscale and Gaussian blur filters
    Image greyscaleBlurredImage = applyGaussianBlur(greyscaleImage);
    assert(greyscaleBlurredImage.width == 3);
    assert(greyscaleBlurredImage.height == 3);
    assert(greyscaleBlurredImage.channels == 1);
    std::vector<unsigned char> expectedGreyscaleBlurredPixels = {0, 255, 76, 150, 92, 124, 100, 18, 91};
    assert(greyscaleBlurredImage.pixels == expectedGreyscaleBlurredPixels);

    // Test the combined greyscale and Sobel edge detection filters
    Image greyscaleEdgeDetectedImage = applySobelEdgeDetection(greyscaleImage);
    assert(greyscaleEdgeDetectedImage.width == 3);
    assert(greyscaleEdgeDetectedImage.height == 3);
    assert(greyscaleEdgeDetectedImage.channels == 1);
    std::vector<unsigned char> expectedGreyscaleEdgeDetectedPixels = {0, 0, 0, 0, 255, 0, 0, 0, 0};
    assert(greyscaleEdgeDetectedImage.pixels == expectedGreyscaleEdgeDetectedPixels);

    // Test the combined greyscale, Gaussian blur, and Sobel edge detection filters
    Image greyscaleBlurredEdgeDetectedImage = applySobelEdgeDetection(greyscaleBlurredImage);
    assert(greyscaleBlurredEdgeDetectedImage.width == 3);
    assert(greyscaleBlurredEdgeDetectedImage.height == 3);
    assert(greyscaleBlurredEdgeDetectedImage.channels == 1);
    std::vector<unsigned char> expectedGreyscaleBlurredEdgeDetectedPixels = {0, 0, 0, 0, 255, 0, 0, 0, 0};
    assert(greyscaleBlurredEdgeDetectedImage.pixels == expectedGreyscaleBlurredEdgeDetectedPixels);

    // Create a large three channel image object
    Image largeThreeChannelImage;
    largeThreeChannelImage.width = 5;
    largeThreeChannelImage.height = 5;
    largeThreeChannelImage.channels = 3;
    std::vector<unsigned char> largeThreeChannelPixels = {0, 0, 0, 255, 0, 0, 0, 255, 0, 0, 0, 255, 255, 255, 255, 20, 40, 60, 40, 60, 80, 60, 80, 100, 80, 100, 120, 100, 120, 140, 200, 100, 50, 50, 100, 150, 100, 50, 200, 150, 200, 50, 50, 150, 200, 30, 30, 30, 60, 60, 60, 90, 90, 90, 120, 120, 120, 150, 150, 150, 255, 255, 0, 0, 255, 255, 255, 0, 255, 10, 20, 30, 240, 180, 120};
    largeThreeChannelImage.pixels = largeThreeChannelPixels;

    // Test the greyscale filter on a large image
    Image largeGreyscaleImage = applyGreyscale(largeThreeChannelImage);
    assert(largeGreyscaleImage.width == 5);
    assert(largeGreyscaleImage.height == 5);
    assert(largeGreyscaleImage.channels == 1);
    std::vector<unsigned char> expectedLargeGreyscalePixels = {0, 76, 150, 29, 255, 36, 56, 76, 96, 116, 124, 91, 82, 168, 126, 30, 60, 90, 120, 150, 226, 179, 105, 18, 191};
    assert(largeGreyscaleImage.pixels == expectedLargeGreyscalePixels);

    // Create a large single channel image object
    Image largeImage;
    largeImage.width = 5;
    largeImage.height = 5;
    largeImage.channels = 1;
    std::vector<unsigned char> largePixels = {10, 20, 30, 40, 50, 15, 25, 35, 45, 55, 20, 30, 100, 50, 60, 25, 35, 45, 55, 65, 30, 40, 50, 60, 70};
    largeImage.pixels = largePixels;

    // Test the Gaussian blur filter on a large image
    Image largeBlurredImage = applyGaussianBlur(largeImage);
    assert(largeBlurredImage.width == 5);
    assert(largeBlurredImage.height == 5);
    assert(largeBlurredImage.channels == 1);
    std::vector<unsigned char> expectedLargeBlurredPixels = {10, 20, 30, 40, 50, 15, 29, 43, 49, 55, 20, 38, 55, 58, 60, 25, 39, 53, 59, 65, 30, 40, 50, 60, 70};
    assert(largeBlurredImage.pixels == expectedLargeBlurredPixels);

    // Test the Sobel edge detection filter on a large image
    Image largeEdgeDetectedImage = applySobelEdgeDetection(largeImage);
    assert(largeEdgeDetectedImage.width == 5);
    assert(largeEdgeDetectedImage.height == 5);
    assert(largeEdgeDetectedImage.channels == 1);
    std::vector<unsigned char> expectedLargeEdgeDetectedPixels = {0, 0, 0, 0, 0, 0, 172, 179, 102, 0, 0, 204, 89, 57, 0, 0, 141, 113, 28, 0, 0, 0, 0, 0, 0};
    assert(largeEdgeDetectedImage.pixels == expectedLargeEdgeDetectedPixels);

    // Test the combined Gaussian blur and Sobel edge detection filters on a large image
    Image largeBlurredEdgeDetectedImage = applySobelEdgeDetection(largeBlurredImage);
    assert(largeBlurredEdgeDetectedImage.width == 5);
    assert(largeBlurredEdgeDetectedImage.height == 5);
    assert(largeBlurredEdgeDetectedImage.channels == 1);
    std::vector<unsigned char> expectedLargeBlurredEdgeDetectedPixels = {0, 0, 0, 0, 0, 0, 132, 117, 86, 0, 0, 132, 89, 52, 0, 0, 111, 80, 50, 0, 0, 0, 0, 0, 0};
    assert(largeBlurredEdgeDetectedImage.pixels == expectedLargeBlurredEdgeDetectedPixels);

    // Test the combined greyscale and Gaussian blur filters on a large image
    Image largeGreyscaleBlurredImage = applyGaussianBlur(largeGreyscaleImage);
    assert(largeGreyscaleBlurredImage.width == 5);
    assert(largeGreyscaleBlurredImage.height == 5);
    assert(largeGreyscaleBlurredImage.channels == 1);
    std::vector<unsigned char> expectedLargeGreyscaleBlurredPixels = {0, 76, 150, 29, 255, 36, 71, 90, 111, 116, 124, 78, 94, 122, 126, 30, 97, 97, 115, 150, 226, 179, 105, 18, 191};
    assert(largeGreyscaleBlurredImage.pixels == expectedLargeGreyscaleBlurredPixels);

    // Test the combined greyscale and Sobel edge detection filters on a large image
    Image largeGreyscaleEdgeDetectedImage = applySobelEdgeDetection(largeGreyscaleImage);
    assert(largeGreyscaleEdgeDetectedImage.width == 5);
    assert(largeGreyscaleEdgeDetectedImage.height == 5);
    assert(largeGreyscaleEdgeDetectedImage.channels == 1);
    std::vector<unsigned char> expectedLargeGreyscaleEdgeDetectedPixels = {0, 0, 0, 0, 0, 0, 207, 111, 243, 0, 0, 23, 255, 211, 0, 0, 255, 39, 255, 0, 0, 0, 0, 0, 0};
    assert(largeGreyscaleEdgeDetectedImage.pixels == expectedLargeGreyscaleEdgeDetectedPixels);

    // Test the combined greyscale, Gaussian blur, and Sobel edge detection filters on a large image
    Image largeGreyscaleBlurredEdgeDetectedImage = applySobelEdgeDetection(largeGreyscaleBlurredImage);
    assert(largeGreyscaleBlurredEdgeDetectedImage.width == 5);
    assert(largeGreyscaleBlurredEdgeDetectedImage.height == 5);
    assert(largeGreyscaleBlurredEdgeDetectedImage.channels == 1);
    std::vector<unsigned char> expectedLargeGreyscaleBlurredEdgeDetectedPixels = {0, 0, 0, 0, 0, 0, 239, 79, 189, 0, 0, 81, 152, 151, 0, 0, 255, 83, 255, 0, 0, 0, 0, 0, 0};
    assert(largeGreyscaleBlurredEdgeDetectedImage.pixels == expectedLargeGreyscaleBlurredEdgeDetectedPixels);

    // Create a tiny three channel image object
    Image parallelTinyThreeChannelImage;
    parallelTinyThreeChannelImage.width = 1;
    parallelTinyThreeChannelImage.height = 1;
    parallelTinyThreeChannelImage.channels = 3;
    std::vector<unsigned char> parallelTinyThreeChannelPixels = {40, 120, 200};
    parallelTinyThreeChannelImage.pixels = parallelTinyThreeChannelPixels;

    // Test the greyscale filter on a tiny image
    Image parallelTinyGreyscaleImage = applyGreyscaleParallel(parallelTinyThreeChannelImage);
    assert(parallelTinyGreyscaleImage.width == 1);
    assert(parallelTinyGreyscaleImage.height == 1);
    assert(parallelTinyGreyscaleImage.channels == 1);
    std::vector<unsigned char> expectedParallelTinyGreyscalePixels = {105};
    assert(parallelTinyGreyscaleImage.pixels == expectedParallelTinyGreyscalePixels);

    // Create a tiny single channel image object
    Image parallelTinyImage;
    parallelTinyImage.width = 1;
    parallelTinyImage.height = 1;
    parallelTinyImage.channels = 1;
    std::vector<unsigned char> parallelTinyPixels = {175};
    parallelTinyImage.pixels = parallelTinyPixels;

    // Test the Gaussian blur filter on a tiny image
    Image parallelTinyBlurredImage = applyGaussianBlurParallel(parallelTinyImage, {}, {}, 0, 1);
    assert(parallelTinyBlurredImage.width == 1);
    assert(parallelTinyBlurredImage.height == 1);
    assert(parallelTinyBlurredImage.channels == 1);
    std::vector<unsigned char> expectedParallelTinyBlurredPixels = {175};
    assert(parallelTinyBlurredImage.pixels == expectedParallelTinyBlurredPixels);

    // Test the Sobel edge detection filter on a tiny image
    Image parallelTinyEdgeDetectedImage = applySobelEdgeDetectionParallel(parallelTinyImage, {}, {}, 0, 1);
    assert(parallelTinyEdgeDetectedImage.width == 1);
    assert(parallelTinyEdgeDetectedImage.height == 1);
    assert(parallelTinyEdgeDetectedImage.channels == 1);
    std::vector<unsigned char> expectedParallelTinyEdgeDetectedPixels = {0};
    assert(parallelTinyEdgeDetectedImage.pixels == expectedParallelTinyEdgeDetectedPixels);

    // Test the combined Gaussian blur and Sobel edge detection filters on a tiny image
    Image parallelTinyBlurredEdgeDetectedImage = applySobelEdgeDetectionParallel(parallelTinyBlurredImage, {}, {}, 0, 1);
    assert(parallelTinyBlurredEdgeDetectedImage.width == 1);
    assert(parallelTinyBlurredEdgeDetectedImage.height == 1);
    assert(parallelTinyBlurredEdgeDetectedImage.channels == 1);
    std::vector<unsigned char> expectedParallelTinyBlurredEdgeDetectedPixels = {0};
    assert(parallelTinyBlurredEdgeDetectedImage.pixels == expectedParallelTinyBlurredEdgeDetectedPixels);

    // Test the combined greyscale and Gaussian blur filters on a tiny image
    Image parallelTinyGreyscaleBlurredImage = applyGaussianBlurParallel(parallelTinyGreyscaleImage, {}, {}, 0, 1);
    assert(parallelTinyGreyscaleBlurredImage.width == 1);
    assert(parallelTinyGreyscaleBlurredImage.height == 1);
    assert(parallelTinyGreyscaleBlurredImage.channels == 1);
    std::vector<unsigned char> expectedParallelTinyGreyscaleBlurredPixels = {105};
    assert(parallelTinyGreyscaleBlurredImage.pixels == expectedParallelTinyGreyscaleBlurredPixels);

    // Test the combined greyscale and Sobel edge detection filters on a tiny image
    Image parallelTinyGreyscaleEdgeDetectedImage = applySobelEdgeDetectionParallel(parallelTinyGreyscaleImage, {}, {}, 0, 1);
    assert(parallelTinyGreyscaleEdgeDetectedImage.width == 1);
    assert(parallelTinyGreyscaleEdgeDetectedImage.height == 1);
    assert(parallelTinyGreyscaleEdgeDetectedImage.channels == 1);
    std::vector<unsigned char> expectedParallelTinyGreyscaleEdgeDetectedPixels = {0};
    assert(parallelTinyGreyscaleEdgeDetectedImage.pixels == expectedParallelTinyGreyscaleEdgeDetectedPixels);

    // Test the combined greyscale, Gaussian blur, and Sobel edge detection filters on a tiny image
    Image parallelTinyGreyscaleBlurredEdgeDetectedImage = applySobelEdgeDetectionParallel(parallelTinyGreyscaleBlurredImage, {}, {}, 0, 1);
    assert(parallelTinyGreyscaleBlurredEdgeDetectedImage.width == 1);
    assert(parallelTinyGreyscaleBlurredEdgeDetectedImage.height == 1);
    assert(parallelTinyGreyscaleBlurredEdgeDetectedImage.channels == 1);
    std::vector<unsigned char> expectedParallelTinyGreyscaleBlurredEdgeDetectedPixels = {0};
    assert(parallelTinyGreyscaleBlurredEdgeDetectedImage.pixels == expectedParallelTinyGreyscaleBlurredEdgeDetectedPixels);

    // Create a small three channel image object
    Image parallelSmallThreeChannelImage;
    parallelSmallThreeChannelImage.width = 2;
    parallelSmallThreeChannelImage.height = 2;
    parallelSmallThreeChannelImage.channels = 3;
    std::vector<unsigned char> parallelSmallThreeChannelPixels = {255, 0, 0, 0, 255, 0, 0, 0, 255, 200, 100, 50};
    parallelSmallThreeChannelImage.pixels = parallelSmallThreeChannelPixels;

    // Test the greyscale filter on a small image
    Image parallelSmallGreyscaleImage = applyGreyscaleParallel(parallelSmallThreeChannelImage);
    assert(parallelSmallGreyscaleImage.width == 2);
    assert(parallelSmallGreyscaleImage.height == 2);
    assert(parallelSmallGreyscaleImage.channels == 1);
    std::vector<unsigned char> expectedParallelSmallGreyscalePixels = {76, 150, 29, 124};
    assert(parallelSmallGreyscaleImage.pixels == expectedParallelSmallGreyscalePixels);

    // Create a small single channel image object
    Image parallelSmallImage;
    parallelSmallImage.width = 2;
    parallelSmallImage.height = 2;
    parallelSmallImage.channels = 1;
    std::vector<unsigned char> parallelSmallPixels = {20, 80, 150, 240};
    parallelSmallImage.pixels = parallelSmallPixels;

    // Test the Gaussian blur filter on a small image
    Image parallelSmallBlurredImage = applyGaussianBlurParallel(parallelSmallImage, {}, {}, 0, 1);
    assert(parallelSmallBlurredImage.width == 2);
    assert(parallelSmallBlurredImage.height == 2);
    assert(parallelSmallBlurredImage.channels == 1);
    std::vector<unsigned char> expectedParallelSmallBlurredPixels = {20, 80, 150, 240};
    assert(parallelSmallBlurredImage.pixels == expectedParallelSmallBlurredPixels);

    // Test the Sobel edge detection filter on a small image
    Image parallelSmallEdgeDetectedImage = applySobelEdgeDetectionParallel(parallelSmallImage, {}, {}, 0, 1);
    assert(parallelSmallEdgeDetectedImage.width == 2);
    assert(parallelSmallEdgeDetectedImage.height == 2);
    assert(parallelSmallEdgeDetectedImage.channels == 1);
    std::vector<unsigned char> expectedParallelSmallEdgeDetectedPixels = {0, 0, 0, 0};
    assert(parallelSmallEdgeDetectedImage.pixels == expectedParallelSmallEdgeDetectedPixels);

    // Test the combined Gaussian blur and Sobel edge detection filters on a small image
    Image parallelSmallBlurredEdgeDetectedImage = applySobelEdgeDetectionParallel(parallelSmallBlurredImage, {}, {}, 0, 1);
    assert(parallelSmallBlurredEdgeDetectedImage.width == 2);
    assert(parallelSmallBlurredEdgeDetectedImage.height == 2);
    assert(parallelSmallBlurredEdgeDetectedImage.channels == 1);
    std::vector<unsigned char> expectedParallelSmallBlurredEdgeDetectedPixels = {0, 0, 0, 0};
    assert(parallelSmallBlurredEdgeDetectedImage.pixels == expectedParallelSmallBlurredEdgeDetectedPixels);

    // Test the combined greyscale and Gaussian blur filters on a small image
    Image parallelSmallGreyscaleBlurredImage = applyGaussianBlurParallel(parallelSmallGreyscaleImage, {}, {}, 0, 1);
    assert(parallelSmallGreyscaleBlurredImage.width == 2);
    assert(parallelSmallGreyscaleBlurredImage.height == 2);
    assert(parallelSmallGreyscaleBlurredImage.channels == 1);
    std::vector<unsigned char> expectedParallelSmallGreyscaleBlurredPixels = {76, 150, 29, 124};
    assert(parallelSmallGreyscaleBlurredImage.pixels == expectedParallelSmallGreyscaleBlurredPixels);

    // Test the combined greyscale and Sobel edge detection filters on a small image
    Image parallelSmallGreyscaleEdgeDetectedImage = applySobelEdgeDetectionParallel(parallelSmallGreyscaleImage, {}, {}, 0, 1);
    assert(parallelSmallGreyscaleEdgeDetectedImage.width == 2);
    assert(parallelSmallGreyscaleEdgeDetectedImage.height == 2);
    assert(parallelSmallGreyscaleEdgeDetectedImage.channels == 1);
    std::vector<unsigned char> expectedParallelSmallGreyscaleEdgeDetectedPixels = {0, 0, 0, 0};
    assert(parallelSmallGreyscaleEdgeDetectedImage.pixels == expectedParallelSmallGreyscaleEdgeDetectedPixels);

    // Test the combined greyscale, Gaussian blur, and Sobel edge detection filters on a small image
    Image parallelSmallGreyscaleBlurredEdgeDetectedImage = applySobelEdgeDetectionParallel(parallelSmallGreyscaleBlurredImage, {}, {}, 0, 1);
    assert(parallelSmallGreyscaleBlurredEdgeDetectedImage.width == 2);
    assert(parallelSmallGreyscaleBlurredEdgeDetectedImage.height == 2);
    assert(parallelSmallGreyscaleBlurredEdgeDetectedImage.channels == 1);
    std::vector<unsigned char> expectedParallelSmallGreyscaleBlurredEdgeDetectedPixels = {0, 0, 0, 0};
    assert(parallelSmallGreyscaleBlurredEdgeDetectedImage.pixels == expectedParallelSmallGreyscaleBlurredEdgeDetectedPixels);

    // Create a three channel image object
    Image parallelThreeChannelImage;
    parallelThreeChannelImage.width = 3;
    parallelThreeChannelImage.height = 3;
    parallelThreeChannelImage.channels = 3;
    std::vector<unsigned char> parallelThreeChannelPixels = {0, 0, 0, 255, 255, 255, 255, 0, 0, 0, 255, 0, 0, 0, 255, 200, 100, 50, 100, 100, 100, 10, 20, 30, 50, 100, 150};
    parallelThreeChannelImage.pixels = parallelThreeChannelPixels;

    // Test the greyscale filter
    Image parallelGreyscaleImage = applyGreyscaleParallel(parallelThreeChannelImage);
    assert(parallelGreyscaleImage.width == 3);
    assert(parallelGreyscaleImage.height == 3);
    assert(parallelGreyscaleImage.channels == 1);
    std::vector<unsigned char> expectedParallelGreyscalePixels = {0, 255, 76, 150, 29, 124, 100, 18, 91};
    assert(parallelGreyscaleImage.pixels == expectedParallelGreyscalePixels);

    // Create a single channel image object
    Image parallelImage;
    parallelImage.width = 3;
    parallelImage.height = 3;
    parallelImage.channels = 1;
    std::vector<unsigned char> parallelPixels = {20, 40, 80, 30, 100, 150, 60, 120, 200};
    parallelImage.pixels = parallelPixels;

    // Test the Gaussian blur filter
    Image parallelBlurredImage = applyGaussianBlurParallel(parallelImage, {}, {}, 0, 1);
    assert(parallelBlurredImage.width == 3);
    assert(parallelBlurredImage.height == 3);
    assert(parallelBlurredImage.channels == 1);
    std::vector<unsigned char> expectedParallelBlurredPixels = {20, 40, 80, 30, 90, 150, 60, 120, 200};
    assert(parallelBlurredImage.pixels == expectedParallelBlurredPixels);

    // Test the Sobel edge detection filter
    Image parallelEdgeDetectedImage = applySobelEdgeDetectionParallel(parallelImage, {}, {}, 0, 1);
    assert(parallelEdgeDetectedImage.width == 3);
    assert(parallelEdgeDetectedImage.height == 3);
    assert(parallelEdgeDetectedImage.channels == 1);
    std::vector<unsigned char> expectedParallelEdgeDetectedPixels = {0, 0, 0, 0, 255, 0, 0, 0, 0};
    assert(parallelEdgeDetectedImage.pixels == expectedParallelEdgeDetectedPixels);

    // Test the combined Gaussian blur and Sobel edge detection filters
    Image parallelBlurredEdgeDetectedImage = applySobelEdgeDetectionParallel(parallelBlurredImage, {}, {}, 0, 1);
    assert(parallelBlurredEdgeDetectedImage.width == 3);
    assert(parallelBlurredEdgeDetectedImage.height == 3);
    assert(parallelBlurredEdgeDetectedImage.channels == 1);
    std::vector<unsigned char> expectedParallelBlurredEdgeDetectedPixels = {0, 0, 0, 0, 255, 0, 0, 0, 0};
    assert(parallelBlurredEdgeDetectedImage.pixels == expectedParallelBlurredEdgeDetectedPixels);

    // Test the combined greyscale and Gaussian blur filters
    Image parallelGreyscaleBlurredImage = applyGaussianBlurParallel(parallelGreyscaleImage, {}, {}, 0, 1);
    assert(parallelGreyscaleBlurredImage.width == 3);
    assert(parallelGreyscaleBlurredImage.height == 3);
    assert(parallelGreyscaleBlurredImage.channels == 1);
    std::vector<unsigned char> expectedParallelGreyscaleBlurredPixels = {0, 255, 76, 150, 92, 124, 100, 18, 91};
    assert(parallelGreyscaleBlurredImage.pixels == expectedParallelGreyscaleBlurredPixels);

    // Test the combined greyscale and Sobel edge detection filters
    Image parallelGreyscaleEdgeDetectedImage = applySobelEdgeDetectionParallel(parallelGreyscaleImage, {}, {}, 0, 1);
    assert(parallelGreyscaleEdgeDetectedImage.width == 3);
    assert(parallelGreyscaleEdgeDetectedImage.height == 3);
    assert(parallelGreyscaleEdgeDetectedImage.channels == 1);
    std::vector<unsigned char> expectedParallelGreyscaleEdgeDetectedPixels = {0, 0, 0, 0, 255, 0, 0, 0, 0};
    assert(parallelGreyscaleEdgeDetectedImage.pixels == expectedParallelGreyscaleEdgeDetectedPixels);

    // Test the combined greyscale, Gaussian blur, and Sobel edge detection filters
    Image parallelGreyscaleBlurredEdgeDetectedImage = applySobelEdgeDetectionParallel(parallelGreyscaleBlurredImage, {}, {}, 0, 1);
    assert(parallelGreyscaleBlurredEdgeDetectedImage.width == 3);
    assert(parallelGreyscaleBlurredEdgeDetectedImage.height == 3);
    assert(parallelGreyscaleBlurredEdgeDetectedImage.channels == 1);
    std::vector<unsigned char> expectedParallelGreyscaleBlurredEdgeDetectedPixels = {0, 0, 0, 0, 255, 0, 0, 0, 0};
    assert(parallelGreyscaleBlurredEdgeDetectedImage.pixels == expectedParallelGreyscaleBlurredEdgeDetectedPixels);

    // Create a large three channel image object
    Image parallelLargeThreeChannelImage;
    parallelLargeThreeChannelImage.width = 5;
    parallelLargeThreeChannelImage.height = 5;
    parallelLargeThreeChannelImage.channels = 3;
    std::vector<unsigned char> parallelLargeThreeChannelPixels = {0, 0, 0, 255, 0, 0, 0, 255, 0, 0, 0, 255, 255, 255, 255, 20, 40, 60, 40, 60, 80, 60, 80, 100, 80, 100, 120, 100, 120, 140, 200, 100, 50, 50, 100, 150, 100, 50, 200, 150, 200, 50, 50, 150, 200, 30, 30, 30, 60, 60, 60, 90, 90, 90, 120, 120, 120, 150, 150, 150, 255, 255, 0, 0, 255, 255, 255, 0, 255, 10, 20, 30, 240, 180, 120};
    parallelLargeThreeChannelImage.pixels = parallelLargeThreeChannelPixels;

    // Test the greyscale filter on a large image
    Image parallelLargeGreyscaleImage = applyGreyscaleParallel(parallelLargeThreeChannelImage);
    assert(parallelLargeGreyscaleImage.width == 5);
    assert(parallelLargeGreyscaleImage.height == 5);
    assert(parallelLargeGreyscaleImage.channels == 1);
    std::vector<unsigned char> expectedParallelLargeGreyscalePixels = {0, 76, 150, 29, 255, 36, 56, 76, 96, 116, 124, 91, 82, 168, 126, 30, 60, 90, 120, 150, 226, 179, 105, 18, 191};
    assert(parallelLargeGreyscaleImage.pixels == expectedParallelLargeGreyscalePixels);

    // Create a large single channel image object
    Image parallelLargeImage;
    parallelLargeImage.width = 5;
    parallelLargeImage.height = 5;
    parallelLargeImage.channels = 1;
    std::vector<unsigned char> parallelLargePixels = {10, 20, 30, 40, 50, 15, 25, 35, 45, 55, 20, 30, 100, 50, 60, 25, 35, 45, 55, 65, 30, 40, 50, 60, 70};
    parallelLargeImage.pixels = parallelLargePixels;

    // Test the Gaussian blur filter on a large image
    Image parallelLargeBlurredImage = applyGaussianBlurParallel(parallelLargeImage, {}, {}, 0, 1);
    assert(parallelLargeBlurredImage.width == 5);
    assert(parallelLargeBlurredImage.height == 5);
    assert(parallelLargeBlurredImage.channels == 1);
    std::vector<unsigned char> expectedParallelLargeBlurredPixels = {10, 20, 30, 40, 50, 15, 29, 43, 49, 55, 20, 38, 55, 58, 60, 25, 39, 53, 59, 65, 30, 40, 50, 60, 70};
    assert(parallelLargeBlurredImage.pixels == expectedParallelLargeBlurredPixels);

    // Test the Sobel edge detection filter on a large image
    Image parallelLargeEdgeDetectedImage = applySobelEdgeDetectionParallel(parallelLargeImage, {}, {}, 0, 1);
    assert(parallelLargeEdgeDetectedImage.width == 5);
    assert(parallelLargeEdgeDetectedImage.height == 5);
    assert(parallelLargeEdgeDetectedImage.channels == 1);
    std::vector<unsigned char> expectedParallelLargeEdgeDetectedPixels = {0, 0, 0, 0, 0, 0, 172, 179, 102, 0, 0, 204, 89, 57, 0, 0, 141, 113, 28, 0, 0, 0, 0, 0, 0};
    assert(parallelLargeEdgeDetectedImage.pixels == expectedParallelLargeEdgeDetectedPixels);

    // Test the combined Gaussian blur and Sobel edge detection filters on a large image
    Image parallelLargeBlurredEdgeDetectedImage = applySobelEdgeDetectionParallel(parallelLargeBlurredImage, {}, {}, 0, 1);
    assert(parallelLargeBlurredEdgeDetectedImage.width == 5);
    assert(parallelLargeBlurredEdgeDetectedImage.height == 5);
    assert(parallelLargeBlurredEdgeDetectedImage.channels == 1);
    std::vector<unsigned char> expectedParallelLargeBlurredEdgeDetectedPixels = {0, 0, 0, 0, 0, 0, 132, 117, 86, 0, 0, 132, 89, 52, 0, 0, 111, 80, 50, 0, 0, 0, 0, 0, 0};
    assert(parallelLargeBlurredEdgeDetectedImage.pixels == expectedParallelLargeBlurredEdgeDetectedPixels);

    // Test the combined greyscale and Gaussian blur filters on a large image
    Image parallelLargeGreyscaleBlurredImage = applyGaussianBlurParallel(parallelLargeGreyscaleImage, {}, {}, 0, 1);
    assert(parallelLargeGreyscaleBlurredImage.width == 5);
    assert(parallelLargeGreyscaleBlurredImage.height == 5);
    assert(parallelLargeGreyscaleBlurredImage.channels == 1);
    std::vector<unsigned char> expectedParallelLargeGreyscaleBlurredPixels = {0, 76, 150, 29, 255, 36, 71, 90, 111, 116, 124, 78, 94, 122, 126, 30, 97, 97, 115, 150, 226, 179, 105, 18, 191};
    assert(parallelLargeGreyscaleBlurredImage.pixels == expectedParallelLargeGreyscaleBlurredPixels);

    // Test the combined greyscale and Sobel edge detection filters on a large image
    Image parallelLargeGreyscaleEdgeDetectedImage = applySobelEdgeDetectionParallel(parallelLargeGreyscaleImage, {}, {}, 0, 1);
    assert(parallelLargeGreyscaleEdgeDetectedImage.width == 5);
    assert(parallelLargeGreyscaleEdgeDetectedImage.height == 5);
    assert(parallelLargeGreyscaleEdgeDetectedImage.channels == 1);
    std::vector<unsigned char> expectedParallelLargeGreyscaleEdgeDetectedPixels = {0, 0, 0, 0, 0, 0, 207, 111, 243, 0, 0, 23, 255, 211, 0, 0, 255, 39, 255, 0, 0, 0, 0, 0, 0};
    assert(parallelLargeGreyscaleEdgeDetectedImage.pixels == expectedParallelLargeGreyscaleEdgeDetectedPixels);

    // Test the combined greyscale, Gaussian blur, and Sobel edge detection filters on a large image
    Image parallelLargeGreyscaleBlurredEdgeDetectedImage = applySobelEdgeDetectionParallel(parallelLargeGreyscaleBlurredImage, {}, {}, 0, 1);
    assert(parallelLargeGreyscaleBlurredEdgeDetectedImage.width == 5);
    assert(parallelLargeGreyscaleBlurredEdgeDetectedImage.height == 5);
    assert(parallelLargeGreyscaleBlurredEdgeDetectedImage.channels == 1);
    std::vector<unsigned char> expectedParallelLargeGreyscaleBlurredEdgeDetectedPixels = {0, 0, 0, 0, 0, 0, 239, 79, 189, 0, 0, 81, 152, 151, 0, 0, 255, 83, 255, 0, 0, 0, 0, 0, 0};
    assert(parallelLargeGreyscaleBlurredEdgeDetectedImage.pixels == expectedParallelLargeGreyscaleBlurredEdgeDetectedPixels);

    return 0;
}