#pragma once

#include <string>
#include <cstddef>

class SharedMemory {
public:
    SharedMemory(const std::string& name, size_t size, bool create = false);
    ~SharedMemory();
    
    void* GetData();
    size_t GetSize() const;
    void Sync();
    
private:
    std::string name_;
    size_t size_;
    int fd_;
    void* data_;
    bool creator_;
};
