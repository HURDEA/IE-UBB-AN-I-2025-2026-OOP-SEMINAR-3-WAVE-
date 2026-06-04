#include "ConsoleUI.h"
#include <iostream>

ConsoleUI::ConsoleUI(TransmissionService& svc) : service(svc) {}

std::string ConsoleUI::priorityToString(Priority p) const {
    switch (p) {
    case Priority::LOW: return "LOW";
    case Priority::NORMAL: return "NORMAL";
    case Priority::IMPORTANT: return "IMPORTANT";
    default: return "UNKNOWN";
    }
}

void ConsoleUI::printMenu() const {
    std::cout << "\n--- TRANSMISSION LOGGER ---\n";
    std::cout << "1. Add Transmission\n2. View All Logs\n3. Search\n4. Filter\n5. Delete\n6. Undo\n7. Redo\n8. Exit\nChoice: ";
}

void ConsoleUI::handleAdd() {
    int id, pInput;
    std::string sender, receiver, content;
    std::cout << "ID: "; std::cin >> id;
    std::cout << "Sender: "; std::cin >> std::ws; std::getline(std::cin, sender);
    std::cout << "Receiver: "; std::getline(std::cin, receiver);
    std::cout << "Content: "; std::getline(std::cin, content);
    std::cout << "Priority (0=LOW, 1=NORMAL, 2=IMPORTANT): "; std::cin >> pInput;

    Priority p = (pInput == 0) ? Priority::LOW : (pInput == 2) ? Priority::IMPORTANT : Priority::NORMAL;
    try {
        service.addTransmission(id, sender, receiver, content, p);
        std::cout << "Added successfully.\n";
    }
    catch (const std::exception& e) { std::cout << "Error: " << e.what() << "\n"; }
}

void ConsoleUI::handleViewAll() const {
    auto logs = service.getAllTransmissions();
    for (const auto& t : logs) {
        std::cout << "[" << t->getId() << "] " << t->getSender() << " -> " << t->getReceiver()
            << " | " << priorityToString(t->getPriority()) << " | " << t->getContent()
            << " | Morse: " << Transmission::getMorseCode(t->getContent()) << "\n";
    }
}

void ConsoleUI::handleSearch() const {
    std::string query; std::cout << "Search term: "; std::cin >> std::ws; std::getline(std::cin, query);
    for (const auto& t : service.search(query)) std::cout << "[" << t->getId() << "] " << t->getSender() << ": " << t->getContent() << "\n";
}

void ConsoleUI::handleFilter() const {
    std::cout << "Filter by (1=Sender, 2=Receiver, 3=Priority): "; int mode; std::cin >> mode;
    std::vector<std::shared_ptr<Transmission>> results;
    if (mode == 1) { std::string s; std::cout << "Sender: "; std::cin >> std::ws; std::getline(std::cin, s); results = service.filterBySender(s); }
    else if (mode == 2) { std::string r; std::cout << "Receiver: "; std::cin >> std::ws; std::getline(std::cin, r); results = service.filterByReceiver(r); }
    else if (mode == 3) { int p; std::cout << "Priority (0/1/2): "; std::cin >> p; results = service.filterByPriority((p == 0) ? Priority::LOW : (p == 2) ? Priority::IMPORTANT : Priority::NORMAL); }
    for (const auto& t : results) std::cout << "[" << t->getId() << "] " << t->getSender() << " -> " << t->getReceiver() << "\n";
}

void ConsoleUI::handleDelete() {
    int id; std::cout << "ID to delete: "; std::cin >> id;
    try { service.deleteTransmission(id); std::cout << "Deleted.\n"; }
    catch (const std::exception& e) { std::cout << "Error: " << e.what() << "\n"; }
}

void ConsoleUI::start() {
    int choice = 0;
    while (choice != 8) {
        printMenu();
        if (!(std::cin >> choice)) { std::cin.clear(); std::cin.ignore(10000, '\n'); continue; }
        switch (choice) {
        case 1: handleAdd(); break;
        case 2: handleViewAll(); break;
        case 3: handleSearch(); break;
        case 4: handleFilter(); break;
        case 5: handleDelete(); break;
        case 6: try { service.undo(); std::cout << "Undone.\n"; }
              catch (const std::exception& e) { std::cout << e.what() << "\n"; } break;
        case 7: try { service.redo(); std::cout << "Redone.\n"; }
              catch (const std::exception& e) { std::cout << e.what() << "\n"; } break;
        }
    }
}