#pragma once
#include "message.h"
#include <vector>
#include <memory>
#include <algorithm>
#include <stdexcept>
#include <fstream>
#include <string>

class Repo {
	std::vector<std::shared_ptr<Transmission>> transmissions;

public:
	virtual ~Repo() = default;

	virtual void add(std::shared_ptr<Transmission> t);
	void remove(int id);
	std::shared_ptr<Transmission> find(int id) const;
	std::vector<std::shared_ptr<Transmission>> getAll() const;
	unsigned long long getSize() const;
};

// File-backed repo: persists every change to disk
class FileTransmissionRepo : public Repo {
	std::string filename;

public:
	explicit FileTransmissionRepo(const std::string& filename) : filename(filename) {}

	void add(std::shared_ptr<Transmission> t) override;
	void saveToFile() const;
};