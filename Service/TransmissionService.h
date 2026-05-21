#pragma once
#include "../Repository/TransmissionRepository.h"

/**
 * @class TransmissionService
 * @brief Coordinates core business rule evaluations, orchestration workflows, and data queries.
 */
class TransmissionService {
private:
    TransmissionRepository& repository;

public:
    /**
     * @brief Initializes service routing reference linking back to source datasets.
     * @param repo Associated lower infrastructure repository architecture map.
     */
    TransmissionService(TransmissionRepository& repo);

    /**
     * @brief Evaluates, safely parses, and appends unique entry sets to dataset trackers.
     * @throws std::runtime_error If verification values clash with pre-existing identification indices.
     */
    void addTransmission(int id, const std::string& sender, const std::string& receiver, const std::string& content, Priority priority);

    /**
     * @brief Drops localized matching reference markers tracking explicit keys.
     * @throws std::runtime_error If matching entry structures are missing from repository tracks.
     */
    void deleteTransmission(int id);

    /** @brief Collects all tracked entries managed across internal boundaries. */
    std::vector<std::shared_ptr<Transmission>> getAllTransmissions() const;

    /** @brief Runs a case-insensitive lookup over the sender and content parameters. */
    std::vector<std::shared_ptr<Transmission>> search(const std::string& query) const;

    /** @brief Restricts evaluation list tracking precise unique sender matches. */
    std::vector<std::shared_ptr<Transmission>> filterBySender(const std::string& sender) const;

    /** @brief Restricts evaluation list tracking precise structural matching levels. */
    std::vector<std::shared_ptr<Transmission>> filterByPriority(Priority priority) const;

    /** @brief Restricts evaluation list tracking precise unique receiving targets. */
    std::vector<std::shared_ptr<Transmission>> filterByReceiver(const std::string& receiver) const;
};