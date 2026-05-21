#include "message.h"
#include <unordered_map>
#include <algorithm>
#include <cctype>

int Transmission::STATIC_ID = 0;

std::string Transmission::getMorseCode(const std::string& content) {
    static const std::unordered_map<char, std::string> morse = {
        {'A', ".-"},   {'B', "-..."}, {'C', "-.-."}, {'D', "-.."},  {'E', "."},
        {'F', "..-."}, {'G', "--."},  {'H', "...."}, {'I', ".."},   {'J', ".---"},
        {'K', "-.-"},  {'L', ".-.."}, {'M', "--"},   {'N', "-."},   {'O', "---"},
        {'P', ".--."}, {'Q', "--.-"}, {'R', ".-."},  {'S', "..."},  {'T', "-"},
        {'U', "..-"},  {'V', "...-"}, {'W', ".--"},  {'X', "-..-"}, {'Y', "-.--"},
        {'Z', "--.."},
        {'0', "-----"}, {'1', ".----"}, {'2', "..---"}, {'3', "...--"}, {'4', "....-"},
        {'5', "....."}, {'6', "-...."}, {'7', "--..."}, {'8', "---.."}, {'9', "----."},
        {' ', "/"}
    };

    std::string result;
    for (char c : content) {
        char upper = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        auto it = morse.find(upper);
        if (it != morse.end()) {
            if (!result.empty() && it->second != "/")
                result += ' ';
            result += it->second;
        }
    }
    return result;
}