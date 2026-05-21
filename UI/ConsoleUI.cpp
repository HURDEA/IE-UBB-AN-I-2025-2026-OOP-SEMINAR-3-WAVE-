#include <iostream>
#include "Repository/TransmissionRepository.h"
#include "Service/TransmissionService.h"
#include "UI/ConsoleUI.h"

int main() {
    std::cout << "Initializing Transmission Logger Suite...\n\n";

    TransmissionRepository repository;
    TransmissionService service(repository);
    ConsoleUI UI(service);

    UI.start();

    std::cout << "\nClosing System Processes Safely.\n";
    return 0;
}