#include "JSONRepository.h"
#include <fstream>

JSONRepository::JSONRepository(const std::string& file) : filename(file) { loadFromFile(); }

std::string JSONRepository::extractValue(const std::string& line, bool isString) {
    size_t colon = line.find(':');
    if (colon == std::string::npos) return "";
    std::string val = line.substr(colon + 1);
    val.erase(0, val.find_first_not_of(" \t"));
    val.erase(val.find_last_not_of(" \t,\r\n") + 1);
    if (isString && val.length() >= 2 && val.front() == '"' && val.back() == '"') return val.substr(1, val.length() - 2);
    return val;
}

void JSONRepository::loadFromFile() {
    std::ifstream file(filename);
    std::string line, sender, receiver, content;
    int id = 0, priority = 1;

    while (std::getline(file, line)) {
        if (line.find("\"id\":") != std::string::npos) id = std::stoi(extractValue(line, false));
        else if (line.find("\"sender\":") != std::string::npos) sender = extractValue(line, true);
        else if (line.find("\"receiver\":") != std::string::npos) receiver = extractValue(line, true);
        else if (line.find("\"priority\":") != std::string::npos) priority = std::stoi(extractValue(line, false));
        else if (line.find("\"content\":") != std::string::npos) {
            content = extractValue(line, true);
            TransmissionRepository::add(std::make_shared<Transmission>(id, sender, receiver, content, static_cast<Priority>(priority)));
        }
    }
}

void JSONRepository::saveToFile() {
    std::ofstream file(filename);
    file << "[\n";
    for (size_t i = 0; i < storage.size(); ++i) {
        auto t = storage[i];
        file << "  {\n    \"id\": " << t->getId() << ",\n    \"sender\": \"" << t->getSender() << "\",\n"
            << "    \"receiver\": \"" << t->getReceiver() << "\",\n    \"priority\": " << static_cast<int>(t->getPriority()) << ",\n"
            << "    \"content\": \"" << t->getContent() << "\"\n  }";
        if (i < storage.size() - 1) file << ",";
        file << "\n";
    }
    file << "]\n";
}

void JSONRepository::add(std::shared_ptr<Transmission> t) { TransmissionRepository::add(t); saveToFile(); }
void JSONRepository::remove(int id) { TransmissionRepository::remove(id); saveToFile(); }