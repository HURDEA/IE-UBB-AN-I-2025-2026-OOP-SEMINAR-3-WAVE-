#pragma once
#include "Repository/Repo.h"  
#include <string>
#include <vector>
#include <memory>
#include <stdexcept>

class Service {
    Repo& repo;

public:
    explicit Service(Repo& repo) : repo(repo) {}

    // Add a transmission. Throws std::runtime_error if the ID already exists.
    // Throws std::invalid_argument if any string field is empty.
    void addTransmission(int id, const std::string& sender, const std::string& receiver,
        const std::string& content, Priority priority);

    // Delete by ID. Throws std::runtime_error if ID does not exist.
    void deleteTransmission(int id);

    // Retrieve all transmissions from the repository.
    std::vector<std::shared_ptr<Transmission>> getAllTransmissions() const;

    // Case-insensitive search across Sender and Content fields.
    std::vector<std::shared_ptr<Transmission>> search(const std::string& query) const;

    // Exact (case-insensitive) match filters.
    std::vector<std::shared_ptr<Transmission>> filterBySender(const std::string& sender)   const;
    std::vector<std::shared_ptr<Transmission>> filterByReceiver(const std::string& receiver) const;
    std::vector<std::shared_ptr<Transmission>> filterByPriority(Priority priority)           const;
};