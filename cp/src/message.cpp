#include "message.hpp"
#include <cstring>
#include <algorithm>

Message::Message() : timestamp(0), valid(false) {
    from.fill(0);
    to.fill(0);
    content.fill(0);
}

void Message::SetFrom(const std::string& login) {
    size_t len = std::min(login.length(), MAX_LOGIN_LENGTH - 1);
    std::copy_n(login.begin(), len, from.begin());
    from[len] = '\0';
}

void Message::SetTo(const std::string& login) {
    size_t len = std::min(login.length(), MAX_LOGIN_LENGTH - 1);
    std::copy_n(login.begin(), len, to.begin());
    to[len] = '\0';
}

void Message::SetContent(const std::string& msg) {
    size_t len = std::min(msg.length(), MAX_MESSAGE_LENGTH - 1);
    std::copy_n(msg.begin(), len, content.begin());
    content[len] = '\0';
}

std::string Message::GetFrom() const {
    return std::string(from.data());
}

std::string Message::GetTo() const {
    return std::string(to.data());
}

std::string Message::GetContent() const {
    return std::string(content.data());
}
