#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <chrono>
#include <ostream>
#include <string>

#include "convolution.hpp"

constexpr size_t ORDER_LIMIT = 100;

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Wrong number of parametrs! Correct use: " << argv[0] << " --n-threads NUM-OF-THREADS\n";
        return 1;
    }

    std::string arg_threads = argv[2];
    size_t height;
    size_t width;
    std::cout << "Enter matrix sizes (first - height, second - width)\n";
    std::cin >> height >> width;
    size_t num_threads = std::min(std::stoul(arg_threads), height);

    size_t window_size;
    std::cout << "Enter window size (number must be odd)\n";
    std::cin >> window_size;
    if (window_size % 2 == 0) {
        std::cout << "I told you it must be odd...\n";
        return 1;
    }

    if (window_size > width || window_size > height) {
        std::cout << "Input matrix must be bigger then window\n";
        return 1;
    }

    int iterations;
    std::cout << "Enter number of iterations\n";
    std::cin >> iterations;

    if (height > ORDER_LIMIT || width > ORDER_LIMIT) {
        std::cout << "Too big matrix, can't deal with it\n";
        return 1;
    }

    matrix::Matrix input_matrix(width, height);

    for (size_t i = 0; i != height; ++i) {
        for (size_t j = 0; j != width; ++j) {
            input_matrix(i, j) = static_cast<double>(std::rand()) / RAND_MAX;
        }
    }

    double win_val = 1.0 / (window_size * window_size);
    matrix::Matrix window(window_size, window_size, win_val);

    std::cout << "Starting...\n";
    auto start = std::chrono::steady_clock::now();
    matrix::Matrix result = convolution::ApplyFilter(input_matrix, window, num_threads, iterations);
    auto end = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "Filtering time: " << duration.count() << " ms\n";
    std::cout << "Result (first 3 rows and columns):\n";
    for (size_t i = 0; i != 3; ++i) {
        for (size_t j = 0; j != 3; ++j) {
            std::cout << result(i, j) << " ";
        }
        std::cout << "\n";
    }

    return 0;
}