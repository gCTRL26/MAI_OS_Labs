#include "../include/os.hpp"

#include <cstring>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

namespace os {

struct ProcessInfo {
    pid_t pid;
    bool is_child;
};

struct SharedMemoryInfo {
    std::string name;
    size_t sz;
    int shm_fd;
};

ProcessHandle Process::Create() {
    pid_t pid = fork();
    if (pid == -1) {
        return nullptr;
    }

    ProcessInfo* info = new ProcessInfo;
    info->pid = pid;
    info->is_child = (pid == 0);

    return info;
}
void Process::Wait(ProcessHandle proc) {
    ProcessInfo* info = static_cast<ProcessInfo*>(proc);

    if (!info->is_child) {
        waitpid(info->pid, nullptr, 0);
    }
}

bool Process::IsChild(ProcessHandle proc) {
    if (!proc) {
        return false;
    }

    ProcessInfo* info = static_cast<ProcessInfo*>(proc);
    return info->is_child;
}

SharedMemoryHandle SharedMemory::Create(const std::string& file, size_t sz) {
    int shm_fd = shm_open(file.c_str(), O_CREAT | O_RDWR, 0666);
    if (shm_fd == -1) {
        return nullptr;
    }

    if (ftruncate(shm_fd, sz) == -1) {
        close(shm_fd);
        return nullptr;
    }

    SharedMemoryInfo* info = new SharedMemoryInfo;
    info->name = file;
    info->shm_fd = shm_fd;
    info->sz = sz;

    return info;
}

void* SharedMemory::Map(SharedMemoryHandle smh) {
    if (!smh) {
        return nullptr;
    }

    SharedMemoryInfo* info = static_cast<SharedMemoryInfo*>(smh);
    void* data = mmap(nullptr, info->sz, PROT_READ | PROT_WRITE, MAP_SHARED, info->shm_fd, 0);
    return (data == MAP_FAILED) ? nullptr : data;
}

void SharedMemory::Unmap(SharedMemoryHandle smh, void* data) {
    if (!smh || !data) return;
    
    SharedMemoryInfo* info = static_cast<SharedMemoryInfo*>(smh);
    munmap(data, info->sz);
}

void SharedMemory::Close(SharedMemoryHandle smh) {
    if (!smh) return;
    
    SharedMemoryInfo* info = static_cast<SharedMemoryInfo*>(smh);
    close(info->shm_fd);
    delete info;
}

void SharedMemory::Remove(const std::string& name) {
    shm_unlink(name.c_str());
}

int System::GetPid() {
    return getpid();
}
bool System::IsExists(const std::string& name) {
    return access(name.c_str(), F_OK) != -1;
}
}