#pragma once

#include <optional>
#include <string>
#include <vector>

#include "../Models/Sample.h"

// 시료 데이터에 대한 CRUD 인터페이스.
class ISampleRepository
{
public:
    virtual ~ISampleRepository() = default;

    virtual bool Create(const Sample& sample) = 0;              // Create: id 중복 시 false
    virtual std::vector<Sample> GetAll() const = 0;              // Read (전체)
    virtual std::optional<Sample> FindById(const std::string& id) const = 0; // Read (단건)
    virtual bool Update(const Sample& sample) = 0;               // Update: 대상 없으면 false
    virtual bool Remove(const std::string& id) = 0;              // Delete: 대상 없으면 false
};
