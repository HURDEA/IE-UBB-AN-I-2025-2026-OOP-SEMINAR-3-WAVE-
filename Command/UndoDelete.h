#pragma once
#include "UndoAction.h"
#include "../Repository/TransmissionRepository.h"

class UndoDelete : public UndoAction {
private:
    std::shared_ptr<TransmissionRepository> repository;
    std::shared_ptr<Transmission> deletedTransmission;
public:
    UndoDelete(std::shared_ptr<TransmissionRepository> repo, std::shared_ptr<Transmission> t);
    void executeUndo() override;
    void executeRedo() override;
};