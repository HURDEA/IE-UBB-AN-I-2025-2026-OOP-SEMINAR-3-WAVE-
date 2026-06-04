#include "CSVRepository.h"
#include <fstream>
#include <sstream>

CSVRepository::CSVRepository(const std::string& file) : filename(file) { loadFromFile(); }

void CSVRepository::loadFromFile() {
    std::ifstream file(filename);
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string idStr, sender, receiver, prioStr, content;
        std::getline(ss, idStr, ','); std::getline(ss, sender, ',');
        std::getline(ss, receiver, ','); std::getline(ss, prioStr, ','); std::getline(ss, content);
        TransmissionRepository::add(std::make_shared<Transmission>(std::stoi(idStr), sender, receiver, content, static_cast<Priority>(std::stoi(prioStr))));
    }
}

void CSVRepository::saveToFile() {
    std::ofstream file(filename);
    for (const auto& t : storage) {
        file << t->getId() << "," << t->getSender() << "," << t->getReceiver() << ","
            << static_cast<int>(t->getPriority()) << "," << t->getContent() << "\n";
    }
}

void CSVRepository::add(std::shared_ptr<Transmission> t) { TransmissionRepository::add(t); saveToFile(); }
void CSVRepository::remove(int id) { TransmissionRepository::remove(id); saveToFile(); }