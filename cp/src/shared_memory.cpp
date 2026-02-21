#include "shared_memory.hpp"
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdexcept>
#include <cstring>

SharedMemory::SharedMemory(const std::string& name, size_t size, bool create)
    : name_(name), size_(size), fd_(-1), data_(nullptr), creator_(create) {
    
    if (create) {
        shm_unlink(name_.c_str());
        fd_ = shm_open(name_.c_str(), O_CREAT | O_RDWR, 0666);
        if (fd_ == -1) {
            throw std::runtime_error("Failed to create shared memory");
        }
        
        if (ftruncate(fd_, size_) == -1) {
            close(fd_);
            throw std::runtime_error("Failed to set shared memory size");
        }
    } else {
        fd_ = shm_open(name_.c_str(), O_RDWR, 0666);
        if (fd_ == -1) {
            throw std::runtime_error("Failed to open shared memory");
        }
    }
    
    data_ = mmap(nullptr, size_, PROT_READ | PROT_WRITE, MAP_SHARED, fd_, 0);
    if (data_ == MAP_FAILED) {
        close(fd_);
        throw std::runtime_error("Failed to map shared memory");
    }
    
    if (create) {
        std::memset(data_, 0, size_);
    }
}

SharedMemory::~SharedMemory() {
    if (data_ != nullptr && data_ != MAP_FAILED) {
        munmap(data_, size_);
    }
    
    if (fd_ != -1) {
        close(fd_);
    }
    
    if (creator_) {
        shm_unlink(name_.c_str());
    }
}

void* SharedMemory::GetData() {
    return data_;
}

size_t SharedMemory::GetSize() const {
    return size_;
}

void SharedMemory::Sync() {
    if (data_ != nullptr) {
        msync(data_, size_, MS_SYNC);
    }
}
