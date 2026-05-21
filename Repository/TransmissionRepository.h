#pragma once
#include "../Domain/Transmission.h"
#include <vector>
#include <memory>

/**
 * @class TransmissionRepository
 * @brief Manages storage abstraction for transmission instances utilizing shared context memory.
 */
class TransmissionRepository {
private:
    std::vector<std::shared_ptr<Transmission>> storage;

public:
    /** @brief Default constructor. */
    TransmissionRepository() = default;

    /**
     * @brief Context-attaches a managed shared object reference to the primary dataset.
     * @param t Shared pointer holding the initialized Transmission object lifecycle.
     */
    void add(std::shared_ptr<Transmission> t);

    /**
     * @brief Discards an explicit transmission element targeted by standard key.
     * @param id Numerical sequence variable identifier.
     */
    void remove(int id);

    /**
     * @brief Inspects elements looking for targeted key value matches.
     * @param id The reference identifier lookup value.
     * @return Tracked pointer data match, or nullptr if none exists.
     */
    std::shared_ptr<Transmission> find(int id);

    /**
     * @brief Yields an explicit copy reference array containing context trackers.
     * @return Dynamic sequence array capturing references safely.
     */
    std::vector<std::shared_ptr<Transmission>> getAll();

    /**
     * @brief Evaluates size density of the underlying storage system.
     * @return Aggregate numerical counter evaluation.
     */
    unsigned long long getSize();
};