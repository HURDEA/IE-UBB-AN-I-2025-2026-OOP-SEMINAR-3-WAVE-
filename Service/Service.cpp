#include "Service/Service.h"   // root-relative
#include <algorithm>
#include <cctype>


static std::string toLower(const std::string& s) {
    std::string r = s;
    std::transform(r.begin(), r.end(), r.begin(),
        [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return r;
}


void Service::addTransmission(int id, const std::string& sender, const std::string& receiver,
    const std::string& content, Priority priority) {
    if (sender.empty())   throw std::invalid_argument("Sender cannot be empty.");
    if (receiver.empty()) throw std::invalid_argument("Receiver cannot be empty.");
    if (content.empty())  throw std::invalid_argument("Content cannot be empty.");
    if (repo.find(id) != nullptr)
        throw std::runtime_error("A transmission with ID " + std::to_string(id) + " already exists.");

    repo.add(std::make_shared<Transmission>(id, sender, receiver, content, priority));
}

void Service::deleteTransmission(int id) {
    if (repo.find(id) == nullptr)
        throw std::runtime_error("Transmission with ID " + std::to_string(id) + " not found.");
    repo.remove(id);
}

std::vector<std::shared_ptr<Transmission>> Service::getAllTransmissions() const {
    return repo.getAll();
}

std::vector<std::shared_ptr<Transmission>> Service::search(const std::string& query) const {
    const std::string q = toLower(query);
    auto all = repo.getAll();
    std::vector<std::shared_ptr<Transmission>> result;
    std::copy_if(all.begin(), all.end(), std::back_inserter(result),
        [&q](const std::shared_ptr<Transmission>& t) {
            return toLower(t->getSender()).find(q) != std::string::npos ||
                toLower(t->getContent()).find(q) != std::string::npos;
        });
    return result;
}

std::vector<std::shared_ptr<Transmission>> Service::filterBySender(const std::string& sender) const {
    const std::string s = toLower(sender);
    auto all = repo.getAll();
    std::vector<std::shared_ptr<Transmission>> result;
    std::copy_if(all.begin(), all.end(), std::back_inserter(result),
        [&s](const std::shared_ptr<Transmission>& t) {
            return toLower(t->getSender()) == s;
        });
    return result;
}

std::vector<std::shared_ptr<Transmission>> Service::filterByReceiver(const std::string& receiver) const {
    const std::string r = toLower(receiver);
    auto all = repo.getAll();
    std::vector<std::shared_ptr<Transmission>> result;
    std::copy_if(all.begin(), all.end(), std::back_inserter(result),
        [&r](const std::shared_ptr<Transmission>& t) {
            return toLower(t->getReceiver()) == r;
        });
    return result;
}

std::vector<std::shared_ptr<Transmission>> Service::filterByPriority(Priority priority) const {
    auto all = repo.getAll();
    std::vector<std::shared_ptr<Transmission>> result;
    std::copy_if(all.begin(), all.end(), std::back_inserter(result),
        [priority](const std::shared_ptr<Transmission>& t) {
            return t->getPriority() == priority;
        });
    return result;
}