#pragma once
#include "TransmissionRepository.h"
#include <string>

class JSONRepository : public TransmissionRepository {
private:
    std::string filename;
    void loadFromFile();
    void saveToFile();
    std::string extractValue(const std::string& line, bool isString);

public:
    JSONRepository(const std::string& file);
    void add(std::shared_ptr<Transmission> t) override;
    void remove(int id) override;
};