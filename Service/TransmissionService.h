#pragma once
#include "../Repository/TransmissionRepository.h"
#include "../Command/UndoAction.h"
#include <memory>
#include <vector>

class TransmissionService {
private:
    std::shared_ptr<TransmissionRepository> repository;
    std::vector<std::shared_ptr<UndoAction>> undoStack;
    std::vector<std::shared_ptr<UndoAction>> redoStack;

public:
    TransmissionService(std::shared_ptr<TransmissionRepository> repo);

    void addTransmission(int id, const std::string& sender, const std::string& receiver, const std::string& content, Priority priority);
    void deleteTransmission(int id);

    void undo();
    void redo();

    std::vector<std::shared_ptr<Transmission>> getAllTransmissions() const;
    std::vector<std::shared_ptr<Transmission>> search(const std::string& query) const;
    std::vector<std::shared_ptr<Transmission>> filterBySender(const std::string& sender) const;
    std::vector<std::shared_ptr<Transmission>> filterByPriority(Priority priority) const;
    std::vector<std::shared_ptr<Transmission>> filterByReceiver(const std::string& receiver) const;
};