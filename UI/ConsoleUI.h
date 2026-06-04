#pragma once
#include "../Service/TransmissionService.h"

class ConsoleUI {
private:
    TransmissionService& service;
    void printMenu() const;
    void handleAdd();
    void handleViewAll() const;
    void handleSearch() const;
    void handleFilter() const;
    void handleDelete();
    std::string priorityToString(Priority p) const;

public:
    ConsoleUI(TransmissionService& svc);
    void start();
};