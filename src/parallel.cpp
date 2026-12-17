#include <iostream>
#include <chrono>
#include <string>
#include <vector>
#include <mpi.h>
#include "image_io.h"
#include "filters.h"

/**
 * Performs a halo exchange between the given process and its bordering processes
 * @param local_image The portion of the image the current process is handling
 * @param image_height The height of the complete image
 * @param rank The rank of the current process
 * @param nproc The number of processes used
 * @param top_halo_row The vector to store the bordering values from the top process
 * @param bottom_halo_row The vector to store the bordering values from the bottom process
 * @param comm The MPI communicator to coordinate sending and receiving
 */
void haloExchange(const Image &local_image, int image_height, int rank, int nproc, std::vector<unsigned char> &top_halo_row, std::vector<unsigned char> &bottom_halo_row, MPI_Comm comm) {
    // Ensure the local image has data to work with
    if (local_image.height > 0) {
        // Calculate the top and bottom neighbor rank
        int top_neighbor_rank = rank - 1;
        int bottom_neighbor_rank = rank + 1;

        // Find the number of processes with image data
        int proc_count = std::min(nproc, image_height);

        // Perform the exchange with the top neighbor if there is one
        if (top_neighbor_rank >= 0) {
            // Create a vector to store the top border values from this process and collect those values
            std::vector<unsigned char> top_row(local_image.width);
            for (int i = 0; i < local_image.width; ++i) {
                top_row[i] = local_image.pixels[i];
            }

            // Reset the vector where the border values from the top neighbor will be stored
            top_halo_row = std::vector<unsigned char>(local_image.width);

            // Send the top border values from this process and collect the border values from the top neighbor
            MPI_Sendrecv(top_row.data(), local_image.width, MPI_UNSIGNED_CHAR, top_neighbor_rank, 0, top_halo_row.data(), local_image.width, MPI_UNSIGNED_CHAR, top_neighbor_rank, MPI_ANY_TAG, comm, MPI_STATUS_IGNORE);
        }

        // Perform the exchange with the bottom neighbor if there is one
        if (bottom_neighbor_rank < proc_count) {
            // Create a vector to store the bottom border values from this process and collect those values
            std::vector<unsigned char> bottom_row(local_image.width);
            for (int i = 0; i < local_image.width; ++i) {
                bottom_row[i] = local_image.pixels[((local_image.height - 1) * local_image.width) + i];
            }

            // Reset the vector where the border values from the bottom neighbor will be stored
            bottom_halo_row = std::vector<unsigned char>(local_image.width);

            // Send the bottom border values from this process and collect the border values from the bottom neighbor
            MPI_Sendrecv(bottom_row.data(), local_image.width, MPI_UNSIGNED_CHAR, bottom_neighbor_rank, 0, bottom_halo_row.data(), local_image.width, MPI_UNSIGNED_CHAR, bottom_neighbor_rank, MPI_ANY_TAG, comm, MPI_STATUS_IGNORE);
        }
    }
}

/**
 * Driver function
 * @param argc The number of arguments
 * @param argv The arguments
 * @return The exit status
 */
int main(int argc, char** argv) {
    int rank, nproc, image_height, image_width, image_channels, provided;
    const char *image_path, *output_directory;
    std::chrono::steady_clock::time_point greyscaleStart, greyscaleEnd, blurStart, blurEnd, edgesStart, edgesEnd;
    std::chrono::duration<double> greyscaleDuration, blurDuration, edgesDuration;
    std::string mode_str;
    std::vector<int> counts, offsets;
    std::vector<unsigned char> local_data;
    Image image, greyscaleImage, blurredImage, edgeHighlightedImage;

    // Initialize MPI then get the rank and number of processes
    MPI_Init_thread(&argc, &argv, MPI_THREAD_FUNNELED, &provided);
    MPI_Comm comm = MPI_COMM_WORLD;
    MPI_Comm_rank(comm, &rank);
    MPI_Comm_size(comm, &nproc);

    // Ensure that MPI has the required thread support to use OpenMP
    if (provided < MPI_THREAD_FUNNELED) {
        std::cerr << "MPI does not have the required thread support to use OpenMP\n";
        MPI_Abort(comm, 1);
    }

    // Check command line arguments across all processes
    if (argc == 3) {
        output_directory = "output/";
    } else if (argc != 4) {
        if (rank == 0) {
            std::cerr << "Usage: " << argv[0] << " <image_path> <mode> [output_directory]\n";
        }
        MPI_Abort(comm, 1);
    }

    if (argc == 4) {
        output_directory = argv[3];
    }

    // Every process sets mode_str
    const char* mode = argv[2];
    mode_str = std::string(mode);
    if (mode_str != "all" && mode_str != "edges" && mode_str != "blur" && mode_str != "grey") {
        if (rank == 0) {
            std::cerr << "Invalid mode: " << mode << "\n";
            std::cerr << "Valid modes: all, edges, blur, grey\n";
            std::cerr << "Note: The edges and blur mode both apply the greyscale filter as well\n";
        }
        MPI_Abort(comm, 1);
    }

    // Only Process 0 loads the original image from disk
    if (rank == 0) {
        image_path = argv[1];
        image = loadImage(image_path);
        if (image.pixels.empty()) {
            std::cerr << "Failed to load image: " << image_path << "\n";
            MPI_Abort(comm, 1);
        }

        // Start the timer for the greyscale operation
        greyscaleStart = std::chrono::steady_clock::now();

        // Calculate the work and remainder work
        int work = image.height / nproc;
        int remainder = image.height % nproc;

        // Set the image width, height, and channels to distribute
        image_width = image.width;
        image_height = image.height;
        image_channels = image.channels;

        // Calculate the counts for each process
        counts = std::vector<int>(nproc);
        for (int i = 0; i < nproc; i++) {
            if (remainder != 0) {
                counts[i] = (work + 1) * image.width * image.channels;
                remainder = remainder - 1;
            } else {
                counts[i] = work * image.width * image.channels;
            }
        }

        // Calculate the offsets for each process
        offsets = std::vector<int>(nproc);
        for (int i = 0; i < nproc; i++) {
            if (i == 0) {
                offsets[i] = 0;
            } else {
                offsets[i] = offsets[i - 1] + counts[i - 1];
            }
        }

    } else {
        // Create the vectors to hold the count and offsets in each process
        counts = std::vector<int>(nproc);
        offsets = std::vector<int>(nproc);
    }

    // Distribute the counts and offsets from the root process
    MPI_Bcast(counts.data(), nproc, MPI_INT, 0, comm);
    MPI_Bcast(offsets.data(), nproc, MPI_INT, 0, comm);

    // Scatter the image pixel rows between the processes
    local_data = std::vector<unsigned char>(counts[rank]);
    MPI_Scatterv(image.pixels.data(), counts.data(), offsets.data(), MPI_UNSIGNED_CHAR, local_data.data(), counts[rank], MPI_UNSIGNED_CHAR, 0, comm);

    // Distribute the image width and channel count to the processes
    MPI_Bcast(&image_width, 1, MPI_INT, 0, comm);
    MPI_Bcast(&image_height, 1, MPI_INT, 0, comm);
    MPI_Bcast(&image_channels, 1, MPI_INT, 0, comm);

    // Create the local image for each process to work with
    Image local_image;
    local_image.height = (counts[rank] / image_channels) / image_width;
    local_image.width = image_width;
    local_image.channels = image_channels;
    local_image.pixels = local_data;

    // Apply the parallel greyscale filter
    Image local_greyscale_image = applyGreyscaleParallel(local_image);

    if (rank == 0) {
        // Create the greyscale image to store the combined results
        greyscaleImage.height = image.height;
        greyscaleImage.width = image.width;
        greyscaleImage.channels = 1;
        greyscaleImage.pixels = std::vector<unsigned char>(image.height * image.width);

    }

    // Recalculate the counts to reconstruct the final greyscale image
    for (int i = 0; i < nproc; i++) {
        counts[i] = counts[i] / 3;
    }

    // Recalculate the offsets for reconstructing the finished greyscale image
    for (int i = 0; i < nproc; i++) {
        if (i == 0) {
            offsets[i] = 0;
        } else {
            offsets[i] = offsets[i - 1] + counts[i - 1];
        }
    }

    // Reconstruct the final greyscale image from the pieces among the processes
    MPI_Gatherv(local_greyscale_image.pixels.data(), counts[rank], MPI_UNSIGNED_CHAR, greyscaleImage.pixels.data(), counts.data(), offsets.data(), MPI_UNSIGNED_CHAR, 0, comm);
   
    if (rank == 0) {
        // Calculate and display the duration of the greyscale operation
        greyscaleEnd = std::chrono::steady_clock::now();
        greyscaleDuration = greyscaleEnd - greyscaleStart;
        std::cout << "Greyscale duration: " << greyscaleDuration.count() << " seconds\n";
        if(greyscaleImage.pixels.empty()) {
            std::cerr << "Failed to apply greyscale: " << image_path << "\n";
            MPI_Abort(comm, 1);
        }

        // Save the greyscale image
        if (!saveImage(greyscaleImage, "greyscale.png", output_directory)) {
            std::cerr << "Failed to save greyscale image: " << image_path << "\n";
            MPI_Abort(comm, 1);
        }
    }

    Image local_blurred_image;
    if(mode_str == "blur" || mode_str == "all") {
        MPI_Barrier(comm);
        if (rank == 0) {
            blurStart = std::chrono::steady_clock::now();
        }

        // Exchange halo rows with neighbors
        std::vector<unsigned char> top_halo;
        std::vector<unsigned char> bottom_halo;
        haloExchange(local_greyscale_image, image_height, rank, nproc, top_halo, bottom_halo, comm);

        // Perform parallel Gaussian blur with OpenMP
        int proc_count = std::min(nproc, image_height);
        local_blurred_image = applyGaussianBlurParallel(local_greyscale_image, top_halo, bottom_halo, rank, proc_count);

        // Set up destination image
        if (rank == 0){
            blurredImage.height = image_height;
            blurredImage.width = image_width;
            blurredImage.channels = 1;
            blurredImage.pixels = std::vector<unsigned char> (image_height * image_width);
        }

        // Gather the blurred pieces back into rank 0
        MPI_Gatherv(local_blurred_image.pixels.data(), counts[rank], MPI_UNSIGNED_CHAR, blurredImage.pixels.data(),
            counts.data(), offsets.data(), MPI_UNSIGNED_CHAR, 0, comm);

        if (rank == 0){
            blurEnd = std::chrono::steady_clock::now();
            blurDuration = blurEnd - blurStart;
            std::cout<< "Blur duration: " << blurDuration.count() << " seconds\n";

            if(!saveImage(blurredImage, "blur.png", output_directory)){
                std::cerr << "Failed to save blur image: " << image_path << "\n";
                MPI_Abort(comm, 1);
            }
        }
    }

    if (mode_str == "edges" || mode_str == "all") {
        MPI_Barrier(comm);
        if (rank == 0) {
            edgesStart = std::chrono::steady_clock::now();
        }

        // Exchange halo rows with neighbors
        std::vector<unsigned char> top_halo;
        std::vector<unsigned char> bottom_halo;
        if (mode_str == "edges") {
            haloExchange(local_greyscale_image, image_height, rank, nproc, top_halo, bottom_halo, comm);
        } else {
            haloExchange(local_blurred_image, image_height, rank, nproc, top_halo, bottom_halo, comm);
        }

        // Perform parallel Sobel edge detection with OpenMP
        int proc_count = std::min(nproc, image_height);
        Image local_edge_highlighted_image;
        if (mode_str == "edges") {
            local_edge_highlighted_image = applySobelEdgeDetectionParallel(local_greyscale_image, top_halo, bottom_halo, rank, proc_count);
        } else {
            local_edge_highlighted_image = applySobelEdgeDetectionParallel(local_blurred_image, top_halo, bottom_halo, rank, proc_count);
        }

        // Set up destination image
        if (rank == 0){
            edgeHighlightedImage.height = image_height;
            edgeHighlightedImage.width = image_width;
            edgeHighlightedImage.channels = 1;
            edgeHighlightedImage.pixels = std::vector<unsigned char> (image_height * image_width);
        }

        //Gather the edge highlighted pieces back into rank 0
        MPI_Gatherv(local_edge_highlighted_image.pixels.data(), counts[rank], MPI_UNSIGNED_CHAR, edgeHighlightedImage.pixels.data(),
            counts.data(), offsets.data(), MPI_UNSIGNED_CHAR, 0, comm);

        if (rank == 0){
            edgesEnd = std::chrono::steady_clock::now();
            edgesDuration = edgesEnd - edgesStart;
            std::cout<< "Edges duration: " << edgesDuration.count() << " seconds\n";

            if(!saveImage(edgeHighlightedImage, "edges.png", output_directory)){
                std::cerr << "Failed to save edges image: " << image_path << "\n";
                MPI_Abort(comm, 1);
            }
        }
    }

    if (rank == 0) {
        // Print the total duration of the operations
        if (mode_str == "grey") {
            std::cout << "Total duration of operations: " << greyscaleDuration.count() << " seconds\n";
        } else if (mode_str == "blur") {
            std::cout<<"Total duration of operations: " << (greyscaleDuration + blurDuration).count() <<" seconds\n";
        } else if (mode_str == "edges") {
            std::cout<<"Total duration of operations: " << (greyscaleDuration + edgesDuration).count() <<" seconds\n";
        } else if (mode_str == "all") {
            std::cout<<"Total duration of operations: " << (greyscaleDuration + blurDuration + edgesDuration).count() <<" seconds\n";
        }
    }

    // Clean up MPI and exit the program
    MPI_Finalize();
    return 0;
}
