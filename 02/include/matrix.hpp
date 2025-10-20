#pragma once

#include <cstddef>
#include <vector>

namespace matrix {
    class Matrix {
      public:
        Matrix() = delete;
        Matrix(size_t width, size_t height);
        Matrix(size_t width, size_t height, double val);
        Matrix(const Matrix& other);
        Matrix(Matrix&& other) noexcept;
        ~Matrix() = default;
        Matrix& operator=(const Matrix& other);
        Matrix& operator=(Matrix&& other) noexcept;
        double& operator()(size_t row, size_t col);
        const double& operator()(size_t row, size_t col) const;
        void Swap(Matrix& other);
        size_t GetWidth() const;
        size_t GetHeight() const;
        void AddPadding(size_t padding_size=1);

      private:
        size_t height_;
        size_t width_;
        std::vector<std::vector<double>> data_;
    };
}