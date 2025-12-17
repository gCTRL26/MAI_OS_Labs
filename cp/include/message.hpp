#pragma once

#include <string>
#include <ctime>
#include <array>

constexpr size_t MAX_LOGIN_LENGTH = 32;
constexpr size_t MAX_MESSAGE_LENGTH = 256;

struct Message {
    std::array<char, MAX_LOGIN_LENGTH> from;
    std::array<char, MAX_LOGIN_LENGTH> to;
    std::array<char, MAX_MESSAGE_LENGTH> content;
    time_t timestamp;
    bool valid;
    
    Message();
    void SetFrom(const std::string& login);
    void SetTo(const std::string& login);
    void SetContent(const std::string& msg);
    std::string GetFrom() const;
    std::string GetTo() const;
    std::string GetContent() const;
};
