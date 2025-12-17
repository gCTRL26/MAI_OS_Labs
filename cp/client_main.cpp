#include "client.hpp"
#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <ctime>

void PrintHelp() {
    std::cout << "\nКоманды:\n";
    std::cout << "  @username message - отправить сообщение пользователю\n";
    std::cout << "  history - показать историю полученных сообщений\n";
    std::cout << "  clear - очистить историю\n";
    std::cout << "  help - эта справка\n";
    std::cout << "  quit - выход\n\n";
}

void PrintMessage(const Message& msg) {
    std::time_t t = msg.timestamp;
    char time_str[100];
    std::strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", std::localtime(&t));
    
    std::cout << "[" << time_str << "] " 
              << msg.GetFrom() << ": " << msg.GetContent() << std::endl;
}

int main() {
    std::string login;
    std::cout << "Enter your login: ";
    std::getline(std::cin, login);
    
    Client client(login);
    
    if (!client.Connect()) {
        return 1;
    }

    sleep(1);
    
    PrintHelp();
    
    client.StartReceiving();
    std::string line;
    while (true) {
        std::cout << "> ";
        std::getline(std::cin, line);
        
        if (line.empty()) continue;
        
        if (line == "quit" || line == "q") {
            break;
        }
        else if (line == "help" || line == "h") {
            PrintHelp();
        }
        else if (line == "history") {
            auto messages = client.GetReceivedMessages();
            if (messages.empty()) {
                std::cout << "История сообщений пуста\n";
            } else {
                std::cout << "\n=== История полученных сообщений (" 
                         << messages.size() << ") ===\n";
                for (const auto& msg : messages) {
                    PrintMessage(msg);
                }
                std::cout << "========================\n";
            }
        }
        else if (line == "clear") {
            client.ClearReceivedMessages();
            std::cout << "История очищена\n";
        }
        else if (line[0] == '@') {
            std::istringstream iss(line.substr(1));
            std::string to;
            iss >> to;
            
            std::string message;
            std::getline(iss, message);
            if (!message.empty() && message[0] == ' ') {
                message = message.substr(1);
            }
            
            if (to.empty() || message.empty()) {
                std::cout << "Неверный формат. Используйте: @username сообщение" << std::endl;
                continue;
            }
            
            if (client.SendMessage(to, message)) {
                std::cout << "Сообщение отправлено пользователю " << to << std::endl;
            } else {
                std::cout << "Не удалось отправить сообщение" << std::endl;
            }
        }
        else {
            std::cout << "Неизвестная команда. Введите 'help' для справки\n";
        }
    }
    
    client.Disconnect();
    
    return 0;
}
