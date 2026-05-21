#include "Transmission.h"
#include <cctype>
#include <map>

Transmission::Transmission(int id, const std::string& sender, const std::string& receiver, const std::string& content, Priority priority)
    : id(id), sender(sender), receiver(receiver), content(content), priority(priority) {
}

int Transmission::getId() const { return id; }
std::string Transmission::getSender() const { return sender; }
std::string Transmission::getReceiver() const { return receiver; }
std::string Transmission::getContent() const { return content; }
Priority Transmission::getPriority() const { return priority; }

std::string Transmission::getMorseCode(const std::string& content) {
    static const std::map<char, std::string> morseAlphabet = {
        {'A', ".-"},   {'B', "-..."}, {'C', "-.-."}, {'D', "-.."},  {'E', "."},
        {'F', "..-."}, {'G', "--."},  {'H', "...."}, {'I', ".."},   {'J', ".---"},
        {'K', "-.-"},  {'L', ".-.."}, {'M', "--"},   {'N', "-."},   {'O', "---"},
        {'P', ".--."}, {'Q', "--.-"}, {'R', ".-."},  {'S', "..."},  {'T', "-"},
        {'U', "..-"},  {'V', "...-"}, {'W', ".--"},  {'X', "-..-"}, {'Y', "-.--"},
        {'Z', "--.."}, {'0', "-----"},{'1', ".----"},{'2', "..---"},{'3', "...--"},
        {'4', "....-"},{'5', "....."},{'6', "-...."},{'7', "--..."},{'8', "---.."},
        {'9', "----."}
    };

    std::string result = "";
    bool internalElement = false;

    for (char c : content) {
        if (c == ' ') {
            result += "   ";
            internalElement = false;
            continue;
        }

        char upperC = std::toupper(static_cast<unsigned char>(c));
        auto it = morseAlphabet.find(upperC);
        if (it != morseAlphabet.end()) {
            if (internalElement) {
                result += " ";
            }
            result += it->second;
            internalElement = true;
        }
    }
    return result;
}