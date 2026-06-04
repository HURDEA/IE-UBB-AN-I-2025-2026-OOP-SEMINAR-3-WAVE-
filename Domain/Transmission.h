#pragma once
#include <string>

enum class Priority { LOW, NORMAL, IMPORTANT };

class Transmission {
private:
    int id;
    std::string sender;
    std::string receiver;
    std::string content;
    Priority priority;

public:
    Transmission(int id, const std::string& sender, const std::string& receiver, const std::string& content, Priority priority);

    int getId() const;
    std::string getSender() const;
    std::string getReceiver() const;
    std::string getContent() const;
    Priority getPriority() const;

    static std::string getMorseCode(const std::string& content);
};