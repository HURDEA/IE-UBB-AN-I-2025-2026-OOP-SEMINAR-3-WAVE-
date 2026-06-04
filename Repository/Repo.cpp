#include "Repo.h"


void Repo::add(std::shared_ptr<Transmission> t) {
    transmissions.push_back(t);
}

void Repo::remove(int id) {
    auto it = std::find_if(transmissions.begin(), transmissions.end(),
        [id](const std::shared_ptr<Transmission>& t) { return t->getId() == id; });
    if (it == transmissions.end())
        throw std::runtime_error("Transmission with ID " + std::to_string(id) + " not found.");
    transmissions.erase(it);
}

std::shared_ptr<Transmission> Repo::find(int id) const {
    auto it = std::find_if(transmissions.begin(), transmissions.end(),
        [id](const std::shared_ptr<Transmission>& t) { return t->getId() == id; });
    return (it != transmissions.end()) ? *it : nullptr;
}

std::vector<std::shared_ptr<Transmission>> Repo::getAll() const {
    return transmissions;
}

unsigned long long Repo::getSize() const {
    return transmissions.size();
}


void FileTransmissionRepo::add(std::shared_ptr<Transmission> t) {
    Repo::add(t);
    saveToFile();          // auto-persist on every insert
}

void FileTransmissionRepo::saveToFile() const {
    std::ofstream out(filename);
    if (!out)
        throw std::runtime_error("Cannot open file for writing: " + filename);
    for (const auto& t : getAll())
        out << *t << "\nMorse: " << Transmission::getMorseCode(t->getContent()) << "\n---\n";
}