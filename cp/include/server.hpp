#pragma once

#include "shared_memory.hpp"
#include "message_queue.hpp"
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <pthread.h>

constexpr size_t MAX_CLIENTS = 50;
constexpr size_t HISTORY_SIZE = 1000;

class Server {
public:
    Server();
    ~Server();
    
    void Start();
    void Stop();
    std::vector<Message> GetHistory();
    std::vector<Message> SearchHistory(const std::string& query);
    void PrintClients();
    
private:
    struct ClientInfo {
        std::string login;
        std::string queue_name;
        bool active;
        std::vector<Message> pending_messages;
    };
    
    void ProcessMessages();
    void SaveToHistory(const Message& msg);
    void DeliverPendingMessages(const std::string& login);
    
    static void* MessageProcessorThread(void* arg);
    
    std::unique_ptr<SharedMemory> shared_mem_;
    std::unique_ptr<MessageQueue> main_queue_;
    std::map<std::string, ClientInfo> clients_;
    std::vector<Message> message_history_;
    
    pthread_t processor_thread_;
    bool running_;
    pthread_mutex_t clients_mutex_;
    pthread_mutex_t history_mutex_;
};