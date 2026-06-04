#include "UndoDelete.h"

UndoDelete::UndoDelete(std::shared_ptr<TransmissionRepository> repo, std::shared_ptr<Transmission> t)
    : repository(repo), deletedTransmission(t) {}

void UndoDelete::executeUndo() { repository->add(deletedTransmission); }
void UndoDelete::executeRedo() { repository->remove(deletedTransmission->getId()); }