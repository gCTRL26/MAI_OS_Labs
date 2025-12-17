#include "server.hpp"
#include <iostream>
#include <string>
#include <iomanip>
#include <ctime>

void PrintHelp() {
    std::cout << "\nКоманды:\n";
    std::cout << "  history - показать всю историю\n";
    std::cout << "  search <текст> - поиск по истории\n";
    std::cout << "  clients - список клиентов\n";
    std::cout << "  clear - очистить экран\n";
    std::cout << "  help - эта справка\n";
    std::cout << "  quit - остановить сервер\n\n";
}

void PrintMessage(const Message& msg) {
    std::time_t t = msg.timestamp;
    char time_str[100];
    std::strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", std::localtime(&t));
    
    std::cout << "[" << time_str << "] " 
              << msg.GetFrom() << " -> " << msg.GetTo() 
              << ": " << msg.GetContent() << std::endl;
}

int main() {
    Server server;
    server.Start();
    
    std::cout << "Сервер запущен!\n";
    PrintHelp();
    
    std::string input;
    while (true) {
        std::cout << "server> ";
        std::getline(std::cin, input);
        
        if (input.empty()) continue;
        
        if (input == "quit" || input == "q") {
            break;
        }
        else if (input == "help" || input == "h") {
            PrintHelp();
        }
        else if (input == "history") {
            auto history = server.GetHistory();
            if (history.empty()) {
                std::cout << "История пуста\n";
            } else {
                std::cout << "\n=== История сообщений (" << history.size() << ") ===\n";
                for (const auto& msg : history) {
                    PrintMessage(msg);
                }
                std::cout << "========================\n";
            }
        }
        else if (input.substr(0, 7) == "search ") {
            std::string query = input.substr(7);
            auto results = server.SearchHistory(query);
            if (results.empty()) {
                std::cout << "Ничего не найдено\n";
            } else {
                std::cout << "\n=== Найдено: " << results.size() << " ===\n";
                for (const auto& msg : results) {
                    PrintMessage(msg);
                }
                std::cout << "========================\n";
            }
        }
        else if (input == "clients") {
            server.PrintClients();
        }
        else if (input == "clear") {
            system("clear");
        }
        else {
            std::cout << "Неизвестная команда. Введите 'help' для справки\n";
        }
    }
    
    server.Stop();
    std::cout << "Сервер остановлен\n";
    
    return 0;
}

