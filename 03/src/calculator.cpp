#include "../include/calculator.hpp"

#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <string>
#include <sys/types.h>
#include <unistd.h>

namespace calc {
Child::Child(const std::string& file, SharedData* data) : filename(file), shared_data(data) {}

bool Child::Exec() {
    std::ifstream file(filename);
    if (!file.is_open()) {
        shared_data->is_error_occured = 1;
        return false;
    }

    int num;
    long long sm = 0;
    int count = 0;

    while (file >> num) {
        sm += num;
        ++count;
    }
    
    if (file.bad() || count == 0) {
        shared_data->is_error_occured = 1;
        return false;
    }

    shared_data->sum = sm;
    shared_data->is_res_ready = 1;
    return true;
}

Parent::Parent(const std::string& file) : filename_(file), shm_handle_(nullptr), shared_data_(nullptr), child_proc_(nullptr) {}

bool Parent::CreateSharedMemory() {
    shm_handle_ = os::SharedMemory::Create(SHM_NAME, SHM_SIZE);
    if (!shm_handle_) {
        std::cerr << "Failed to create shared memory" << std::endl;
        return false;
    }

    shared_data_ = static_cast<SharedData*>(os::SharedMemory::Map(shm_handle_));
    if (!shared_data_) {
        std::cerr << "Failed to map shared memory" << std::endl;
        os::SharedMemory::Close(shm_handle_);
        return false;
    }
    memset(shared_data_, 0, SHM_SIZE);
    return true;
}

bool Parent::CreateChild() {
    child_proc_ = os::Process::Create();
    if (!child_proc_) {
        std::cerr << "Failed to create child" << std::endl;
        return false;
    }
    return true;
}

void Parent::Wait() {
    os::Process::Wait(child_proc_);
}

void Parent::Clean() {
    if (shared_data_) {
        os::SharedMemory::Unmap(shm_handle_, shared_data_);
    }
    if (shm_handle_) {
        os::SharedMemory::Close(shm_handle_);
    }
    os::SharedMemory::Remove(SHM_NAME);
}

bool Parent::CalculateSum() {
    if (!CreateSharedMemory()) {
        return false;
    }

    if (!CreateChild()) {
        Clean();
        return false;
    }

    if (os::Process::IsChild(child_proc_)) {
        Child child(filename_, shared_data_);
        bool suc = child.Exec();
        exit(suc ? 0 : 1);
    } else {
        Wait();
        if (shared_data_->is_error_occured) {
            std::cerr << "Failed to sum" << std::endl;
            return false;
        }

        if (shared_data_->is_res_ready) {
            std::cout << "Sum: " << shared_data_->sum << std::endl;
            return true;
        } 
    }

    return false;
}

Parent::~Parent() {
    Clean();
}
}