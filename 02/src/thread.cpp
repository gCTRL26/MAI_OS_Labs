#include <cstddef>
#include <pthread.h>
#include <utility>
#include <system_error>

#include "thread.hpp"

namespace os {
    struct ThreadInfo {
        pthread_t thread;
    };

    Thread::Thread(void_func func) : function_(func) {
        thread_handle_ = new ThreadInfo();
    }

    Thread::Thread(Thread&& other) noexcept : function_(other.function_), thread_handle_(other.thread_handle_) {
        other.function_ = nullptr;
        other.thread_handle_ = nullptr;
    }

    Thread& Thread::operator=(Thread&& other) noexcept {
        if (this == &other) return *this;
        Thread temp = std::move(other);
        Swap(temp);
        return *this;
    }

    void Thread::Swap(Thread& other) {
        std::swap(function_, other.function_);
        std::swap(thread_handle_, other.thread_handle_);
    }

    void Thread::Run(void* data) {
        int ans = pthread_create(&(thread_handle_->thread), NULL, function_, data);
        if (ans != 0) {
            throw std::system_error(ans, std::system_category(), "pthread creation failed");
        }
    }

    void Thread::Join() {
        int ans = pthread_join(thread_handle_->thread, NULL);
        if (ans != 0) {
            throw std::system_error(ans, std::system_category(), "pthread_join failed");
        }
    }

    Thread::~Thread() noexcept {
        delete thread_handle_;
    }
}