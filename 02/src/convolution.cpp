#include <algorithm>
#include <cstddef>
#include <vector>

#include "convolution.hpp"
#include "thread.hpp"

namespace convolution {
    void* ConvolutionThread(void* args) {
        ThreadData* data = static_cast<ThreadData*>(args);

        size_t kernel_height = data->kernel->GetHeight();
        size_t kernel_width = data->kernel->GetWidth();

        for (size_t i = data->start_row; i != data->end_row; ++i) {
            for (size_t j = 0; j != data->output->GetWidth(); ++j) {
                double weighted_sum = 0.0;

                for (size_t ki = 0; ki != kernel_height; ++ki) {
                    for (size_t kj = 0; kj != kernel_width; ++kj) {
                        weighted_sum += (*data->input)(i + ki, j + kj) * (*data->kernel)(ki, kj);
                    }
                }

                (*data->output)(i, j) = weighted_sum;
            }
        }
        return nullptr;
    }

    matrix::Matrix ApplyFilter(const matrix::Matrix& input, matrix::Matrix& kernel, int max_threads, int iters) {
        matrix::Matrix current = input;
        size_t padding_size = (kernel.GetWidth() - 1) / 2;

        for (int i = 0; i != iters; ++i) {
            matrix::Matrix padded = current;
            padded.AddPadding(padding_size);

            matrix::Matrix next(current.GetWidth(), current.GetHeight());
            int actual_threads = std::min(max_threads, static_cast<int>(current.GetHeight()));

            std::vector<os::Thread> threads;
            std::vector<ThreadData> thread_data_arr(actual_threads);

            size_t rows_per_thread = current.GetHeight() / actual_threads;
            size_t remain_rows = current.GetHeight() % actual_threads;

            size_t start_row = 0;
            for (int i = 0; i != actual_threads; ++i) {
                size_t end_row = start_row + rows_per_thread;
                if (i < remain_rows) {
                    ++end_row;
                }

                thread_data_arr[i].input = &padded;
                thread_data_arr[i].output = &next;
                thread_data_arr[i].kernel = &kernel;
                thread_data_arr[i].start_row = start_row;
                thread_data_arr[i].end_row = end_row;

                threads.emplace_back(ConvolutionThread);
                threads.back().Run(&thread_data_arr[i]);

                start_row = end_row;
            }

            for (auto& thread : threads) {
                thread.Join();
            }

            current = std::move(next);

        }

        return current;
    }

}