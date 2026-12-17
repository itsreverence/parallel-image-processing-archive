image_processor: src/main.cpp src/image_io.cpp src/filters.cpp include/image_io.h include/filters.h third_party/stb_image.h third_party/stb_image_write.h
	g++ -std=c++17 -Wall -Wextra -Ithird_party -Iinclude src/main.cpp src/image_io.cpp src/filters.cpp -o image_processor

parallel_image_processor: src/parallel.cpp src/image_io.cpp src/filters.cpp include/image_io.h include/filters.h third_party/stb_image.h third_party/stb_image_write.h
	mpicxx -std=c++17 -Wall -Wextra -Ithird_party -Iinclude -fopenmp src/parallel.cpp src/image_io.cpp src/filters.cpp -o parallel_image_processor

test_filters_build: src/test_filters.cpp src/filters.cpp include/image_io.h include/filters.h
	g++ -std=c++17 -Wall -Wextra -Iinclude -fopenmp src/test_filters.cpp src/filters.cpp -o test_filters

test_mpi_build: src/test_mpi.cpp src/image_io.cpp src/filters.cpp include/image_io.h include/filters.h
	g++ -std=c++17 -Wall -Wextra -Iinclude -Ithird_party -fopenmp src/test_mpi.cpp src/image_io.cpp src/filters.cpp -o test_mpi

test_filters: test_filters_build
	./test_filters

test_mpi: parallel_image_processor test_mpi_build
	./test_mpi

test: test_filters test_mpi

clean:
	rm -f image_processor parallel_image_processor test_filters test_mpi
