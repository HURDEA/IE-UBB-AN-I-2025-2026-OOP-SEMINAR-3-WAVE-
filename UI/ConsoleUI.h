#pragma once
#include "../Service/TransmissionService.h"

/**
 * @class ConsoleUI
 * @brief Presentation layout layer driving standard menu console loops.
 */
class ConsoleUI {
private:
    TransmissionService& service;

    /** @brief Renders main options listing dashboard to standard system buffers. */
    void printMenu() const;

    /** @brief Collects incoming operator information to process entry submission. */
    void handleAdd();

    /** @brief Displays full history tracking references mapping parameters cleanly. */
    void handleViewAll() const;

    /** @brief Runs targeted text scans across tracked message storage. */
    void handleSearch() const;

    /** @brief Routes context filtration commands using operational properties. */
    void handleFilter() const;

    /** @brief Deletes a tracking structure from records via standard ID mapping keys. */
    void handleDelete();

    /** @brief String conversion formatter parsing system Priority structural states. */
    std::string priorityToString(Priority p) const;

public:
    /**
     * @brief Bonds interface instance routing context straight to execution engines.
     * @param svc Associated core software workflow coordinator instance.
     */
    ConsoleUI(TransmissionService& svc);

    /** @brief Controls primary context loops handling execution selections. */
    void start();
};