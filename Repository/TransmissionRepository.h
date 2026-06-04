#pragma once
#include "../Domain/Transmission.h"
#include <vector>
#include <memory>

class TransmissionRepository {
protected:
    std::vector<std::shared_ptr<Transmission>> storage;

public:
    TransmissionRepository() = default;
    virtual ~TransmissionRepository() = default;

    virtual void add(std::shared_ptr<Transmission> t);
    virtual void remove(int id);
    virtual std::shared_ptr<Transmission> find(int id);
    virtual std::vector<std::shared_ptr<Transmission>> getAll();
    virtual unsigned long long getSize();
};