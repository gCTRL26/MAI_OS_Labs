#pragma once

#include "shared_memory.hpp"
#include "message_queue.hpp"
#include <string>
#include <memory>
#include <vector>
#include <pthread.h>

class Client {
public:
    explicit Client(const std::string& login);
    ~Client();
    
    bool Connect();
    void Disconnect();
    bool SendMessage(const std::string& to, const std::string& content);
    void StartReceiving();
    void StopReceiving();
    std::vector<Message> GetReceivedMessages();
    void ClearReceivedMessages();
    
private:
    static void* ReceiveThread(void* arg);
    void ReceiveMessages();
    void SaveReceivedMessage(const Message& msg);
    
    std::string login_;
    std::string queue_name_;
    
    std::unique_ptr<SharedMemory> server_mem_;
    std::unique_ptr<MessageQueue> server_queue_;
    std::unique_ptr<SharedMemory> client_mem_;
    std::unique_ptr<MessageQueue> client_queue_;
    
    pthread_t receiver_thread_;
    bool receiving_;
    bool connected_;
    
    std::vector<Message> received_messages_;
    pthread_mutex_t messages_mutex_;
};