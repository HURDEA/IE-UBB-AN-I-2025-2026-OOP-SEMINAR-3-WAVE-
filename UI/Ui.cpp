#include "UI/UI.h"   
#include <iostream>
#include <limits>

static void flushLine() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void UI::printMenu() const {
    std::cout << "\n-------------------------------------------\n"
        << "         TRANSMISSION LOGGER\n"
        << "-------------------------------------------\n"
        << " 1. Add New Transmission\n"
        << " 2. View All Logs\n"
        << " 3. Search (Sender / Content)\n"
        << " 4. Filter (Sender / Receiver / Priority)\n"
        << " 5. Delete Transmission\n"
        << " 6. Undo Last Action  [next seminar]\n"
        << " 7. Redo Last Action  [next seminar]\n"
        << " 8. Exit\n"
        << "-------------------------------------------\n"
        << "Choice: ";
}

void UI::printResults(const std::vector<std::shared_ptr<Transmission>>& list) const {
    if (list.empty()) {
        std::cout << "[No transmissions found]\n";
        return;
    }
    for (const auto& t : list) {
        std::cout << "\n" << *t << "\n"
            << "Morse: " << Transmission::getMorseCode(t->getContent()) << "\n"
            << "---\n";
    }
    std::cout << "[" << list.size() << " result(s)]\n";
}

Priority UI::readPriority() const {
    std::cout << "Priority (0 = LOW, 1 = NORMAL, 2 = IMPORTANT): ";
    int p = 1;
    std::cin >> p;
    flushLine();
    switch (p) {
    case 0: return Priority::LOW;
    case 2: return Priority::IMPORTANT;
    default: return Priority::NORMAL;
    }
}


void UI::handleAdd() {
    int id;
    std::string sender, receiver, content;

    std::cout << "ID: ";
    std::cin >> id;
    flushLine();

    std::cout << "Sender: ";   std::getline(std::cin, sender);
    std::cout << "Receiver: "; std::getline(std::cin, receiver);
    std::cout << "Content: ";  std::getline(std::cin, content);
    Priority p = readPriority();

    try {
        service.addTransmission(id, sender, receiver, content, p);
        std::cout << "[OK] Transmission #" << id << " logged.\n";
        std::cout << "Morse preview: " << Transmission::getMorseCode(content) << "\n";
    }
    catch (const std::exception& e) {
        std::cout << "[ERROR] " << e.what() << "\n";
    }
}

void UI::handleViewAll() {
    printResults(service.getAllTransmissions());
}

void UI::handleSearch() {
    std::string query;
    std::cout << "Search (sender or content): ";
    std::getline(std::cin, query);
    printResults(service.search(query));
}

void UI::handleFilter() {
    std::cout << "Filter by: 1 = Sender   2 = Receiver   3 = Priority\nChoice: ";
    int choice;
    std::cin >> choice;
    flushLine();

    if (choice == 1) {
        std::string s;
        std::cout << "Sender: ";
        std::getline(std::cin, s);
        printResults(service.filterBySender(s));
    }
    else if (choice == 2) {
        std::string r;
        std::cout << "Receiver: ";
        std::getline(std::cin, r);
        printResults(service.filterByReceiver(r));
    }
    else if (choice == 3) {
        Priority p = readPriority();
        printResults(service.filterByPriority(p));
    }
    else {
        std::cout << "[ERROR] Invalid filter option.\n";
    }
}

void UI::handleDelete() {
    int id;
    std::cout << "Enter ID to delete: ";
    std::cin >> id;
    flushLine();
    try {
        service.deleteTransmission(id);
        std::cout << "[OK] Transmission #" << id << " deleted.\n";
    }
    catch (const std::exception& e) {
        std::cout << "[ERROR] " << e.what() << "\n";
    }
}


void UI::run() {
    int choice = 0;
    do {
        printMenu();
        std::cin >> choice;
        flushLine();
        switch (choice) {
        case 1: handleAdd();      break;
        case 2: handleViewAll();  break;
        case 3: handleSearch();   break;
        case 4: handleFilter();   break;
        case 5: handleDelete();   break;
        case 6: std::cout << "[INFO] Undo will be implemented next seminar.\n"; break;
        case 7: std::cout << "[INFO] Redo will be implemented next seminar.\n"; break;
        case 8: std::cout << "Exiting Transmission Logger.\n"; break;
        default: std::cout << "[ERROR] Invalid option — try again.\n";
        }
    } while (choice != 8);
}