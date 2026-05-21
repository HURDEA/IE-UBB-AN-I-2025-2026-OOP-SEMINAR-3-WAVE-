#pragma once
#include "Service/Service.h"   

class UI {
    Service& service;

    void printMenu()    const;
    void printResults(const std::vector<std::shared_ptr<Transmission>>& list) const;
    Priority readPriority() const;

    void handleAdd();
    void handleViewAll();
    void handleSearch();
    void handleFilter();
    void handleDelete();

public:
    explicit UI(Service& service) : service(service) {}
    void run();
};