#pragma once
#include "TransmissionRepository.h"
#include <string>

class CSVRepository : public TransmissionRepository {
private:
    std::string filename;
    void loadFromFile();
    void saveToFile();

public:
    CSVRepository(const std::string& file);
    void add(std::shared_ptr<Transmission> t) override;
    void remove(int id) override;
};