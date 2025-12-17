#pragma once

#include "message.hpp"
#include <pthread.h>
#include <semaphore.h>

constexpr size_t QUEUE_SIZE = 100;

struct MessageQueueData {
    Message messages[QUEUE_SIZE];
    size_t read_index;
    size_t write_index;
    size_t count;
    pthread_mutex_t mutex;
    sem_t semaphore;
};

class MessageQueue {
public:
    explicit MessageQueue(MessageQueueData* data, bool initialize = false);
    ~MessageQueue() = default;
    
    bool Push(const Message& msg);
    bool Pop(Message& msg);
    size_t Size() const;
    bool IsEmpty() const;
    
private:
    MessageQueueData* data_;
};
