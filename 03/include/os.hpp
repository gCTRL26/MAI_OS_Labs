#pragma once

#include <cstddef>
#include <string>

namespace os {

struct ProcessInfo;
using ProcessHandle = ProcessInfo*;

struct SharedMemoryInfo;
using SharedMemoryHandle = SharedMemoryInfo*;

class Process {
  public:
    static bool IsChild(ProcessHandle proc);
    static ProcessHandle Create();
    static void Wait(ProcessHandle proc);
};

class SharedMemory {
  public:
    static SharedMemoryHandle Create(const std::string& file, size_t sz);
    static void* Map(SharedMemoryHandle smh);
    static void Unmap(SharedMemoryHandle smh, void* data);
    static void Close(SharedMemoryHandle smh);
    static void Remove(const std::string& name);
};

class System {
  public:
    int GetPid();
    bool IsExists(const std::string& name);
};
}