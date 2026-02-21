#include "message_queue.hpp"
#include <cstring>

MessageQueue::MessageQueue(MessageQueueData* data, bool initialize) : data_(data) {
    if (initialize) {
        data_->read_index = 0;
        data_->write_index = 0;
        data_->count = 0;
        
        pthread_mutexattr_t attr;
        pthread_mutexattr_init(&attr);
        pthread_mutexattr_setpshared(&attr, PTHREAD_PROCESS_SHARED);
        pthread_mutex_init(&data_->mutex, &attr);
        pthread_mutexattr_destroy(&attr);
        
        sem_init(&data_->semaphore, 1, 0);
    }
}

bool MessageQueue::Push(const Message& msg) {
    pthread_mutex_lock(&data_->mutex);
    
    if (data_->count >= QUEUE_SIZE) {
        pthread_mutex_unlock(&data_->mutex);
        return false;
    }
    
    data_->messages[data_->write_index] = msg;
    data_->write_index = (data_->write_index + 1) % QUEUE_SIZE;
    data_->count++;
    
    pthread_mutex_unlock(&data_->mutex);
    sem_post(&data_->semaphore);
    
    return true;
}

bool MessageQueue::Pop(Message& msg) {
    pthread_mutex_lock(&data_->mutex);
    
    if (data_->count == 0) {
        pthread_mutex_unlock(&data_->mutex);
        return false;
    }
    
    msg = data_->messages[data_->read_index];
    data_->read_index = (data_->read_index + 1) % QUEUE_SIZE;
    data_->count--;
    
    pthread_mutex_unlock(&data_->mutex);
    
    return true;
}

size_t MessageQueue::Size() const {
    return data_->count;
}

bool MessageQueue::IsEmpty() const {
    return data_->count == 0;
}
