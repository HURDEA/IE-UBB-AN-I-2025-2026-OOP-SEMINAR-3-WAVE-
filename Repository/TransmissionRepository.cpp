#include "TransmissionRepository.h"
#include <algorithm>

void TransmissionRepository::add(std::shared_ptr<Transmission> t) {
    storage.push_back(t);
}

void TransmissionRepository::remove(int id) {
    auto it = std::remove_if(storage.begin(), storage.end(), [id](const std::shared_ptr<Transmission>& t) {
        return t->getId() == id;
        });
    storage.erase(it, storage.end());
}

std::shared_ptr<Transmission> TransmissionRepository::find(int id) {
    auto it = std::find_if(storage.begin(), storage.end(), [id](const std::shared_ptr<Transmission>& t) {
        return t->getId() == id;
        });
    if (it != storage.end()) {
        return *it;
    }
    return nullptr;
}

std::vector<std::shared_ptr<Transmission>> TransmissionRepository::getAll() {
    return storage;
}

unsigned long long TransmissionRepository::getSize() {
    return storage.size();
}