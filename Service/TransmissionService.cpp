#include "TransmissionService.h"
#include "../Command/UndoAdd.h"
#include "../Command/UndoDelete.h"
#include <stdexcept>
#include <algorithm>
#include <iterator>

TransmissionService::TransmissionService(std::shared_ptr<TransmissionRepository> repo) : repository(repo) {}

void TransmissionService::addTransmission(int id, const std::string& sender, const std::string& receiver, const std::string& content, Priority priority) {
    if (repository->find(id) != nullptr) throw std::runtime_error("Transmission ID already exists.");
    auto t = std::make_shared<Transmission>(id, sender, receiver, content, priority);
    repository->add(t);
    undoStack.push_back(std::make_shared<UndoAdd>(repository, t));
    redoStack.clear();
}

void TransmissionService::deleteTransmission(int id) {
    auto t = repository->find(id);
    if (t == nullptr) throw std::runtime_error("Transmission ID not found.");
    repository->remove(id);
    undoStack.push_back(std::make_shared<UndoDelete>(repository, t));
    redoStack.clear();
}

void TransmissionService::undo() {
    if (undoStack.empty()) throw std::runtime_error("No available actions to undo.");
    auto action = undoStack.back();
    action->executeUndo();
    redoStack.push_back(action);
    undoStack.pop_back();
}

void TransmissionService::redo() {
    if (redoStack.empty()) throw std::runtime_error("No available actions to redo.");
    auto action = redoStack.back();
    action->executeRedo();
    undoStack.push_back(action);
    redoStack.pop_back();
}

std::vector<std::shared_ptr<Transmission>> TransmissionService::getAllTransmissions() const { return repository->getAll(); }

std::vector<std::shared_ptr<Transmission>> TransmissionService::search(const std::string& query) const {
    std::vector<std::shared_ptr<Transmission>> source = repository->getAll(), output;
    std::string lowerQuery = query;
    std::transform(lowerQuery.begin(), lowerQuery.end(), lowerQuery.begin(), ::tolower);
    std::copy_if(source.begin(), source.end(), std::back_inserter(output), [&lowerQuery](const auto& t) {
        std::string sName = t->getSender(), sText = t->getContent();
        std::transform(sName.begin(), sName.end(), sName.begin(), ::tolower);
        std::transform(sText.begin(), sText.end(), sText.begin(), ::tolower);
        return (sName.find(lowerQuery) != std::string::npos || sText.find(lowerQuery) != std::string::npos);
        });
    return output;
}

std::vector<std::shared_ptr<Transmission>> TransmissionService::filterBySender(const std::string& sender) const {
    std::vector<std::shared_ptr<Transmission>> source = repository->getAll(), output;
    std::copy_if(source.begin(), source.end(), std::back_inserter(output), [&sender](const auto& t) { return t->getSender() == sender; });
    return output;
}

std::vector<std::shared_ptr<Transmission>> TransmissionService::filterByPriority(Priority priority) const {
    std::vector<std::shared_ptr<Transmission>> source = repository->getAll(), output;
    std::copy_if(source.begin(), source.end(), std::back_inserter(output), [priority](const auto& t) { return t->getPriority() == priority; });
    return output;
}

std::vector<std::shared_ptr<Transmission>> TransmissionService::filterByReceiver(const std::string& receiver) const {
    std::vector<std::shared_ptr<Transmission>> source = repository->getAll(), output;
    std::copy_if(source.begin(), source.end(), std::back_inserter(output), [&receiver](const auto& t) { return t->getReceiver() == receiver; });
    return output;
}