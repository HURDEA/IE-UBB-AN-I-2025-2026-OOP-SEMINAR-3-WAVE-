#pragma once
#include <string>
#include <ostream>

enum class Priority { LOW, NORMAL, IMPORTANT };

class Transmission {
    int id;
    std::string sender;
    std::string receiver;
    std::string content;
    Priority priority;
    static int STATIC_ID;

public:
    // Constructor with explicit ID — used by the Service layer
    Transmission(int id, const std::string& sender, const std::string& receiver,
        const std::string& content, Priority priority)
        : id(id), sender(sender), receiver(receiver), content(content), priority(priority) {
    }

    // Constructor with auto-generated ID — kept for backward compatibility
    Transmission(const std::string& sender, const std::string& receiver,
        const std::string& content, Priority priority)
        : id(STATIC_ID++), sender(sender), receiver(receiver), content(content), priority(priority) {
    }

    int  getId()  const { return id; }
    std::string getSender()   const { return sender; }
    std::string getReceiver() const { return receiver; }
    std::string getContent()  const { return content; }
    Priority    getPriority() const { return priority; }

    // Translates a string to Morse code dots/dashes
    static std::string getMorseCode(const std::string& content);

    friend std::ostream& operator<<(std::ostream& os, const Transmission& t) {
        os << "ID: " << t.id
            << "\nSender: " << t.sender
            << "\nReceiver: " << t.receiver
            << "\nContent: " << t.content
            << "\nPriority: ";
        switch (t.priority) {
        case Priority::LOW:       os << "LOW";       break;
        case Priority::NORMAL:    os << "NORMAL";    break;
        case Priority::IMPORTANT: os << "IMPORTANT"; break;
        }
        return os;
    }
};