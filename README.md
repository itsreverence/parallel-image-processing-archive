# Parallel Image Processing

A C++17 comparison of sequential and parallel image filters. The program splits an image into horizontal strips, processes them with MPI and OpenMP, and rejoins the results. The challenge is keeping an edge that crosses two strips from turning into a visible seam.

| Original | Grayscale | Gaussian blur | Sobel edges |
|:---:|:---:|:---:|:---:|
| ![NASA astronaut Eileen Collins](test_images/astronaut.png) | ![Grayscale portrait](docs/greyscale.png) | ![Smoothed portrait](docs/blur.png) | ![Detected contours after smoothing](docs/edges.png) |

This is a snapshot of a 2026 Illinois State University team project. The images above come from the parallel program in `all` mode. The [filter implementations](src/filters.cpp), [MPI driver](src/parallel.cpp) and [recorded measurements](docs/timings.csv) are available for inspection.

## Run locally

Use Linux with GNU Make, a C++17 compiler with OpenMP, and an MPI implementation that provides both `mpicxx` and `mpiexec`. On Ubuntu, install `build-essential`, `mpich` and `libmpich-dev`. The image reader and writer are included.

From the repository root, build both executables and run the same input through each.

```sh
make image_processor parallel_image_processor
./image_processor test_images/astronaut.png all output/sequential
OMP_NUM_THREADS=4 mpiexec -n 3 ./parallel_image_processor test_images/astronaut.png all output/parallel
```

Both programs take an input path, a mode and an optional output directory. The default directory is `output`. Use separate directories for comparisons because later runs overwrite files.

| Mode | Operations in order |
|---|---|
| `grey` | Grayscale |
| `blur` | Grayscale, Gaussian blur |
| `edges` | Grayscale, Sobel |
| `all` | Grayscale, Gaussian blur, Sobel |

The two edge modes differ intentionally. Smoothing first suppresses fine texture. Each program saves all intermediate images. To check the example above, compare the PNGs with the following commands. A successful comparison produces no output.

```sh
cmp output/sequential/greyscale.png output/parallel/greyscale.png
cmp output/sequential/gaussian_blur.png output/parallel/blur.png
cmp output/sequential/sobel_edge_detection.png output/parallel/edges.png
```

## How the processes cooperate

1. Rank zero reads RGB pixels and divides rows among processes. The first ranks take one extra row when the height is uneven. `MPI_Scatterv` distributes the unequal strips.
2. OpenMP threads convert pixels to grayscale. Each pixel depends only on its own RGB values.
3. Blur and Sobel each use a 3 × 3 neighborhood. Before each operation, neighboring ranks exchange their outer rows with `MPI_Sendrecv`. These copies, called halo rows, give a thread the missing pixels just across a strip boundary. In `all` mode the second exchange sends blurred rows.
4. `MPI_Gatherv` collects each result on rank zero for writing. That keeps file handling simple but makes one process responsible for the full image and all disk I/O.

## What scaled well?

The team measured four square image sizes and four modes on Expanse and an ISU Linux server. Each combination had one sequential configuration and 16 parallel configurations, with five runs apiece. The [CSV](docs/timings.csv) contains 2,720 recorded times in seconds, with scheduler identifiers removed.

![Median filter time falls as process count increases on Expanse. On the ISU server it rises between four and eight processes.](docs/scaling.png)

Each point is the median of five runs in `all` mode with eight OpenMP threads per process. Shading shows the full range. The panels use different vertical scales. For a 4096 × 4096 image, moving from four to eight processes reduced the recorded median on Expanse from 77.9 to 61.7 ms. On the ISU server it increased from 233.2 to 249.7 ms. The timings alone cannot identify the cause.

These historical measurements cover filtering and communication inside the timed stages. They exclude startup, image loading and PNG writes. The course Makefile sets no explicit compiler optimization level. Treat these results as observations about those runs, not predictions for another machine.

To rebuild the figure, run `python3 docs/plot.py` with Matplotlib installed. The script checks that every configuration has five distinct run numbers before plotting.

## Tests and cluster runs

```sh
OMP_NUM_THREADS=4 make test
make clean
```

[Filter tests](src/test_filters.cpp) exercise pixel calculations. [MPI tests](src/test_mpi.cpp) compare outputs with expected pixels using 1, 3, 5 and 6 ranks on a five-row fixture. This covers uneven partitions and ranks with no work. Open MPI may need oversubscription enabled for six ranks on small machines. The sequential build may warn about ignored OpenMP pragmas in the shared source. The parallel build enables them with `-fopenmp`.

For Slurm, build both programs on the cluster first. Check the partition, allocation and MPI launcher in [expanse.sb](expanse.sb). Supply your own account through the scheduler if required. This command submits one job.

```sh
sbatch --ntasks=4 --ntasks-per-node=4 --cpus-per-task=2 expanse.sb test_images/astronaut.png all 5 parallel
```

The [full sweep](run_expanse.sh) submits 272 jobs with five runs each. Check allocation limits before using it. The example job alone is enough to try the workflow.

## Contributors and sources

- [itsreverence](https://github.com/itsreverence) wrote the sequential filters, parallel grayscale conversion, initial halo exchange, and MPI driver integration for edge detection. Also contributed tests, CI and benchmark automation.
- [Dreadpool233](https://github.com/Dreadpool233) implemented parallel Gaussian blur and worked on halo exchange and verification.
- [Ntayres](https://github.com/Ntayres) implemented the parallel Sobel filter and contributed performance runs and charts.

The original portrait is NASA’s photograph of Eileen Collins from [scikit-image](https://scikit-image.org/docs/0.25.x/api/skimage.data.html#skimage.data.astronaut). The bundled [stb_image](third_party/stb_image.h) and [stb_image_write](third_party/stb_image_write.h) headers retain their license notices.

The team used generative AI to study algorithms, diagnose bugs, review parallelization ideas and deliverables, generate the Makefile and test inputs, and import Expanse results into the workbook. The archive README and plot were prepared with AI assistance. The C++ sources and course Makefile are unchanged.
