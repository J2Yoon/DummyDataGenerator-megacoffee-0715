#pragma once

#include <optional>
#include <string>
#include <vector>

#include "../Models/Order.h"

// 주문 데이터에 대한 CRUD 인터페이스.
class IOrderRepository
{
public:
    virtual ~IOrderRepository() = default;

    virtual bool Create(const Order& order) = 0;                 // Create: 주문번호 중복 시 false
    virtual std::vector<Order> GetAll() const = 0;                // Read (전체)
    virtual std::optional<Order> FindById(const std::string& orderId) const = 0; // Read (단건)
    virtual bool Update(const Order& order) = 0;                  // Update: 대상 없으면 false
    virtual bool Remove(const std::string& orderId) = 0;          // Delete: 대상 없으면 false
};
