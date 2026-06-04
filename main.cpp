#include <iostream>
#include "Repository/RepositoryFactory.h"
#include "Service/TransmissionService.h"
#include "UI/ConsoleUI.h"

int main() {
    std::cout << "Initializing Transmission Logger Suite...\n";
    std::cout << "Select Storage Engine (memory, csv, json): ";
    std::string dbType;
    std::cin >> dbType;

    // Factory Pattern: Dynamically injects the selected persistence strategy
    auto repository = RepositoryFactory::createRepository(dbType, "data." + dbType);
    TransmissionService service(repository);
    ConsoleUI UI(service);

    UI.start();

    std::cout << "\nClosing System Processes Safely.\n";
    return 0;
}