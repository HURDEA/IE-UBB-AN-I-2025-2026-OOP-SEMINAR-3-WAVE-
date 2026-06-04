#include "RepositoryFactory.h"
#include "CSVRepository.h"
#include "JSONRepository.h"

std::shared_ptr<TransmissionRepository> RepositoryFactory::createRepository(const std::string& type, const std::string& filename) {
    if (type == "csv") return std::make_shared<CSVRepository>(filename);
    if (type == "json") return std::make_shared<JSONRepository>(filename);
    return std::make_shared<TransmissionRepository>(); // Default fallback to volatile memory
}