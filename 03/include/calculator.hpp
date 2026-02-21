#pragma once

#include "os.hpp"

#include <cstddef>
#include <string>
#include <sys/types.h>

namespace calc {
struct SharedData {
    long long sum;
    int is_res_ready;
    int is_error_occured;
};

class Child {
  private:
    std::string filename;
    SharedData* shared_data;
  public:
    Child(const std::string& file, SharedData* data);
    bool Exec();
};

class Parent {
  private:
    std::string filename_;
    static constexpr const char* SHM_NAME = "/sum_shm";
    static constexpr size_t SHM_SIZE = sizeof(SharedData);

    os::SharedMemoryHandle shm_handle_;
    SharedData* shared_data_;
    os::ProcessHandle child_proc_;

    bool CreateSharedMemory();
    bool CreateChild();
    void Wait();
    void Clean();
  public:
    Parent(const std::string& file);
    bool CalculateSum();
    ~Parent();
};
}
