#include "client.hpp"
#include <iostream>
#include <ctime>
#include <unistd.h>

Client::Client(const std::string& login)
    : login_(login), queue_name_("/chat_client_" + login),
      receiving_(false), connected_(false) {
    pthread_mutex_init(&messages_mutex_, nullptr);
}

Client::~Client() {
    Disconnect();
    pthread_mutex_destroy(&messages_mutex_);
}

bool Client::Connect() {
    try {
        server_mem_ = std::make_unique<SharedMemory>("/chat_server_mq",
                                                     sizeof(MessageQueueData), false);
        auto* server_queue_data = static_cast<MessageQueueData*>(server_mem_->GetData());
        server_queue_ = std::make_unique<MessageQueue>(server_queue_data, false);
        
        client_mem_ = std::make_unique<SharedMemory>(queue_name_,
                                                     sizeof(MessageQueueData), true);
        auto* client_queue_data = static_cast<MessageQueueData*>(client_mem_->GetData());
        client_queue_ = std::make_unique<MessageQueue>(client_queue_data, true);
        
        Message connect_msg;
        connect_msg.SetFrom(login_);
        connect_msg.SetTo("SERVER");
        connect_msg.SetContent("CONNECT");
        connect_msg.timestamp = std::time(nullptr);
        connect_msg.valid = true;
        
        server_queue_->Push(connect_msg);
        connected_ = true;
        
        std::cout << "Connected to server as " << login_ << std::endl;
        return true;
        
    } catch (const std::exception& e) {
        std::cerr << "Connection failed: " << e.what() << std::endl;
        return false;
    }
}

void Client::Disconnect() {
    if (connected_) {
        Message disconnect_msg;
        disconnect_msg.SetFrom(login_);
        disconnect_msg.SetTo("SERVER");
        disconnect_msg.SetContent("DISCONNECT");
        disconnect_msg.timestamp = std::time(nullptr);
        disconnect_msg.valid = true;
        
        server_queue_->Push(disconnect_msg);
    }
    
    StopReceiving();
    connected_ = false;
}

bool Client::SendMessage(const std::string& to, const std::string& content) {
    if (!connected_) {
        std::cerr << "Not connected to server" << std::endl;
        return false;
    }
    
    Message msg;
    msg.SetFrom(login_);
    msg.SetTo(to);
    msg.SetContent(content);
    msg.timestamp = std::time(nullptr);
    msg.valid = true;
    
    return server_queue_->Push(msg);
}

void Client::StartReceiving() {
    receiving_ = true;
    pthread_create(&receiver_thread_, nullptr, ReceiveThread, this);
}

void Client::StopReceiving() {
    if (receiving_) {
        receiving_ = false;
        pthread_join(receiver_thread_, nullptr);
    }
}

void* Client::ReceiveThread(void* arg) {
    auto* client = static_cast<Client*>(arg);
    client->ReceiveMessages();
    return nullptr;
}

void Client::ReceiveMessages() {
    while (receiving_) {
        Message msg;
        if (client_queue_->Pop(msg)) {
            if (msg.valid) {
                SaveReceivedMessage(msg);
                std::cout << "\n[" << msg.GetFrom() << "]: " 
                         << msg.GetContent() << std::endl;
                std::cout << "> " << std::flush;
            }
        }
        usleep(50000);
    }
}

void Client::SaveReceivedMessage(const Message& msg) {
    pthread_mutex_lock(&messages_mutex_);
    received_messages_.push_back(msg);
    pthread_mutex_unlock(&messages_mutex_);
}

std::vector<Message> Client::GetReceivedMessages() {
    pthread_mutex_lock(&messages_mutex_);
    std::vector<Message> copy = received_messages_;
    pthread_mutex_unlock(&messages_mutex_);
    return copy;
}

void Client::ClearReceivedMessages() {
    pthread_mutex_lock(&messages_mutex_);
    received_messages_.clear();
    pthread_mutex_unlock(&messages_mutex_);
}
