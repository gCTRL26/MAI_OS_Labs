#pragma once

#include <cstddef>

#include "matrix.hpp"

namespace convolution {
    struct ThreadData {
        const matrix::Matrix* input;
        matrix::Matrix* output;
        const matrix::Matrix* kernel;
        size_t start_row;
        size_t end_row;
    };

    void* ConvolutionThread(void* arg);
    matrix::Matrix ApplyFilter(const matrix::Matrix& input, matrix::Matrix& kernel, int max_threads, int iters);
}