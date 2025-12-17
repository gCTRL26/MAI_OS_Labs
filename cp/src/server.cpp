#include "server.hpp"
#include <iostream>
#include <algorithm>
#include <cstring>
#include <unistd.h>

Server::Server() : running_(false) {
    shared_mem_ = std::make_unique<SharedMemory>("/chat_server_mq", 
                                                 sizeof(MessageQueueData), true);
    
    auto* queue_data = static_cast<MessageQueueData*>(shared_mem_->GetData());
    main_queue_ = std::make_unique<MessageQueue>(queue_data, true);
    
    pthread_mutex_init(&clients_mutex_, nullptr);
    pthread_mutex_init(&history_mutex_, nullptr);
    
    message_history_.reserve(HISTORY_SIZE);
}

Server::~Server() {
    Stop();
    pthread_mutex_destroy(&clients_mutex_);
    pthread_mutex_destroy(&history_mutex_);
}

void Server::Start() {
    running_ = true;
    pthread_create(&processor_thread_, nullptr, MessageProcessorThread, this);
    std::cout << "Server started" << std::endl;
}

void Server::Stop() {
    if (running_) {
        running_ = false;
        pthread_join(processor_thread_, nullptr);
        std::cout << "Server stopped" << std::endl;
    }
}

void* Server::MessageProcessorThread(void* arg) {
    auto* server = static_cast<Server*>(arg);
    server->ProcessMessages();
    return nullptr;
}

void Server::ProcessMessages() {
    while (running_) {
        Message msg;
        if (main_queue_->Pop(msg)) {
            if (!msg.valid) {
                continue;
            }
            
            std::string to = msg.GetTo();
            std::string from = msg.GetFrom();
            
            if (to == "SERVER") {
                pthread_mutex_lock(&clients_mutex_);
                
                if (clients_.find(from) == clients_.end()) {
                    ClientInfo info;
                    info.login = from;
                    info.queue_name = "/chat_client_" + from;
                    info.active = true;
                    clients_[from] = info;
                    std::cout << "Client connected: " << from << std::endl;
                    
                    DeliverPendingMessages(from);
                } else {
                    clients_[from].active = true;
                    DeliverPendingMessages(from);
                    std::cout << "Client reconnected: " << from << std::endl;
                }
                
                pthread_mutex_unlock(&clients_mutex_);
            } else {
                SaveToHistory(msg);
                
                pthread_mutex_lock(&clients_mutex_);
                auto it = clients_.find(to);
                
                if (it != clients_.end()) {
                    if (it->second.active) {
                        try {
                            SharedMemory client_mem(it->second.queue_name, 
                                                   sizeof(MessageQueueData), false);
                            auto* client_queue_data = static_cast<MessageQueueData*>(
                                client_mem.GetData());
                            MessageQueue client_queue(client_queue_data, false);
                            
                            if (client_queue.Push(msg)) {
                                std::cout << "Message delivered from " << from 
                                         << " to " << to << std::endl;
                            } else {
                                it->second.pending_messages.push_back(msg);
                                std::cout << "Queue full, message buffered for " << to << std::endl;
                            }
                        } catch (const std::exception& e) {
                            it->second.active = false;
                            it->second.pending_messages.push_back(msg);
                            std::cerr << "Client offline, message buffered for " << to << std::endl;
                        }
                    } else {
                        it->second.pending_messages.push_back(msg);
                        std::cout << "Message buffered for offline user " << to << std::endl;
                    }
                } else {
                    std::cerr << "Unknown recipient: " << to << std::endl;
                }
                
                pthread_mutex_unlock(&clients_mutex_);
            }
        }
        
        usleep(10000);
    }
}

void Server::SaveToHistory(const Message& msg) {
    pthread_mutex_lock(&history_mutex_);
    
    if (message_history_.size() >= HISTORY_SIZE) {
        message_history_.erase(message_history_.begin());
    }
    
    message_history_.push_back(msg);
    
    pthread_mutex_unlock(&history_mutex_);
}

void Server::DeliverPendingMessages(const std::string& login) {
    auto& client = clients_[login];
    
    if (client.pending_messages.empty()) return;
    
    try {
        SharedMemory client_mem(client.queue_name, 
                               sizeof(MessageQueueData), false);
        auto* client_queue_data = static_cast<MessageQueueData*>(
            client_mem.GetData());
        MessageQueue client_queue(client_queue_data, false);
        
        std::vector<Message> failed;
        for (const auto& msg : client.pending_messages) {
            if (!client_queue.Push(msg)) {
                failed.push_back(msg);
            }
        }
        
        size_t delivered = client.pending_messages.size() - failed.size();
        client.pending_messages = failed;
        
        if (delivered > 0) {
            std::cout << "Delivered " << delivered << " pending messages to " 
                     << login << std::endl;
        }
        
    } catch (const std::exception& e) {
        std::cerr << "Failed to deliver pending messages: " << e.what() << std::endl;
    }
}

std::vector<Message> Server::GetHistory() {
    pthread_mutex_lock(&history_mutex_);
    std::vector<Message> copy = message_history_;
    pthread_mutex_unlock(&history_mutex_);
    return copy;
}

std::vector<Message> Server::SearchHistory(const std::string& query) {
    std::vector<Message> results;
    
    pthread_mutex_lock(&history_mutex_);
    
    for (const auto& msg : message_history_) {
        std::string content = msg.GetContent();
        if (content.find(query) != std::string::npos) {
            results.push_back(msg);
        }
    }
    
    pthread_mutex_unlock(&history_mutex_);
    
    return results;
}

void Server::PrintClients() {
    pthread_mutex_lock(&clients_mutex_);
    
    if (clients_.empty()) {
        std::cout << "Нет подключенных клиентов\n";
    } else {
        std::cout << "\n=== Клиенты (" << clients_.size() << ") ===\n";
        for (const auto& pair : clients_) {
            const auto& info = pair.second;
            std::cout << "  " << info.login 
                     << " [" << (info.active ? "онлайн" : "оффлайн") << "]";
            if (!info.pending_messages.empty()) {
                std::cout << " (непрочитанных: " << info.pending_messages.size() << ")";
            }
            std::cout << std::endl;
        }
        std::cout << "========================\n";
    }
    
    pthread_mutex_unlock(&clients_mutex_);
}
