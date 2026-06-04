#pragma once
#include "UndoAction.h"
#include "../Repository/TransmissionRepository.h"

class UndoAdd : public UndoAction {
private:
    std::shared_ptr<TransmissionRepository> repository;
    std::shared_ptr<Transmission> addedTransmission;
public:
    UndoAdd(std::shared_ptr<TransmissionRepository> repo, std::shared_ptr<Transmission> t);
    void executeUndo() override;
    void executeRedo() override;
};