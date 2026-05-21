#include "TransmissionService.h"
#include <stdexcept>
#include <algorithm>

TransmissionService::TransmissionService(TransmissionRepository& repo) : repository(repo) {}

void TransmissionService::addTransmission(int id, const std::string& sender, const std::string& receiver, const std::string& content, Priority priority) {
    if (repository.find(id) != nullptr) {
        throw std::runtime_error("Transmission parsing fault: Identifier key already exists.");
    }
    auto t = std::make_shared<Transmission>(id, sender, receiver, content, priority);
    repository.add(t);
}

void TransmissionService::deleteTransmission(int id) {
    if (repository.find(id) == nullptr) {
        throw std::runtime_error("Deletion validation context missing: Identifier lookup mismatch.");
    }
    repository.remove(id);
}

std::vector<std::shared_ptr<Transmission>> TransmissionService::getAllTransmissions() const {
    return repository.getAll();
}

std::vector<std::shared_ptr<Transmission>> TransmissionService::search(const std::string& query) const {
    std::vector<std::shared_ptr<Transmission>> source = repository.getAll();
    std::vector<std::shared_ptr<Transmission>> output;

    std::string lowerQuery = query;
    std::transform(lowerQuery.begin(), lowerQuery.end(), lowerQuery.begin(), [](unsigned char c) { return std::tolower(c); });

    std::copy_if(source.begin(), source.end(), std::back_inserter(output), [&lowerQuery](const std::shared_ptr<Transmission>& t) {
        std::string sName = t->getSender();
        std::string sText = t->getContent();

        std::transform(sName.begin(), sName.end(), sName.begin(), [](unsigned char c) { return std::tolower(c); });
        std::transform(sText.begin(), sText.end(), sText.begin(), [](unsigned char c) { return std::tolower(c); });

        return (sName.find(lowerQuery) != std::string::npos || sText.find(lowerQuery) != std::string::npos);
        });

    return output;
}

std::vector<std::shared_ptr<Transmission>> TransmissionService::filterBySender(const std::string& sender) const {
    std::vector<std::shared_ptr<Transmission>> source = repository.getAll();
    std::vector<std::shared_ptr<Transmission>> output;

    std::copy_if(source.begin(), source.end(), std::back_inserter(output), [&sender](const std::shared_ptr<Transmission>& t) {
        return t->getSender() == sender;
        });
    return output;
}

std::vector<std::shared_ptr<Transmission>> TransmissionService::filterByPriority(Priority priority) const {
    std::vector<std::shared_ptr<Transmission>> source = repository.getAll();
    std::vector<std::shared_ptr<Transmission>> output;

    std::copy_if(source.begin(), source.end(), std::back_inserter(output), [priority](const std::shared_ptr<Transmission>& t) {
        return t->getPriority() == priority;
        });
    return output;
}

std::vector<std::shared_ptr<Transmission>> TransmissionService::filterByReceiver(const std::string& receiver) const {
    std::vector<std::shared_ptr<Transmission>> source = repository.getAll();
    std::vector<std::shared_ptr<Transmission>> output;

    std::copy_if(source.begin(), source.end(), std::back_inserter(output), [&receiver](const std::shared_ptr<Transmission>& t) {
        return t->getReceiver() == receiver;
        });
    return output;
}