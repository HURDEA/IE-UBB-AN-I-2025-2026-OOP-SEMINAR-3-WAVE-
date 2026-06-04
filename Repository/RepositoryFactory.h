#pragma once
#include "TransmissionRepository.h"
#include <string>
#include <memory>

class RepositoryFactory {
public:
    static std::shared_ptr<TransmissionRepository> createRepository(const std::string& type, const std::string& filename);
};