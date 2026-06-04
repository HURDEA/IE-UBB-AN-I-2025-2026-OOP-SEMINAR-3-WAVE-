#include "UndoAdd.h"

UndoAdd::UndoAdd(std::shared_ptr<TransmissionRepository> repo, std::shared_ptr<Transmission> t)
    : repository(repo), addedTransmission(t) {}

void UndoAdd::executeUndo() { repository->remove(addedTransmission->getId()); }
void UndoAdd::executeRedo() { repository->add(addedTransmission); }