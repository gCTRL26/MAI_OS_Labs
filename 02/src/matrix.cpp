#include <cstddef>
#include <utility>
#include <vector>

#include "matrix.hpp"

namespace matrix {
    Matrix::Matrix(size_t width, size_t height) : height_(height), width_(width) {
        data_.resize(height);
        for (size_t i = 0; i < height; ++i) {
            data_[i].resize(width, 0.0);
        }
    }

    Matrix::Matrix(size_t width, size_t height, double val) : height_(height), width_(width) {
        data_.resize(height);
        for (size_t i = 0; i < height; ++i) {
            data_[i].resize(width, val);
        }
    }

    Matrix::Matrix(const Matrix& other) : height_(other.height_), width_(other.width_), data_(other.data_) {
    }

    Matrix::Matrix(Matrix&& other) noexcept: height_(other.height_), width_(other.width_), data_(std::move(other.data_)){
        other.height_ = 0;
        other.width_ = 0;
    }

    void Matrix::Swap(Matrix& other) {
        std::swap(height_, other.height_);
        std::swap(width_, other.width_);
        std::swap(data_, other.data_);
    }

    Matrix& Matrix::operator=(const Matrix& other) {
        if (this == &other) return *this;
        Matrix temp = other;
        Swap(temp);
        return *this;
    }

    Matrix& Matrix::operator=(Matrix&& other) noexcept {
        if (this == &other) return *this; 
        Matrix temp = std::move(other);
        Swap(temp);
        return *this;
    }

    double& Matrix::operator()(size_t row, size_t col) {
        return data_[row][col];
    }

    const double& Matrix::operator()(size_t row, size_t col) const {
        return data_[row][col];
    }

    void Matrix::AddPadding(size_t padding_size) {
        std::vector<double> new_row(width_ + 2 * padding_size, 0.0);
        for (size_t i = 0; i != padding_size; ++i) {
            data_.insert(data_.begin(), new_row);
            data_.push_back(new_row);
        }

        for (auto& row : data_) {
            row.insert(row.begin(), padding_size, 0.0);
            row.insert(row.end(), padding_size, 0.0);
        }

        height_ = data_.size();
        width_ = data_[0].size();
    }
    
    size_t Matrix::GetHeight() const {
        return height_;
    }

    size_t Matrix::GetWidth() const {
        return width_;
    }
}