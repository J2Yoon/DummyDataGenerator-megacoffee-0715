#pragma once

#include <string>
#include <vector>

#include "../Json/JsonValue.h"
#include "IOrderRepository.h"

// IOrderRepository의 JSON 파일 기반 구현체.
// 생성 시 파일에서 데이터를 불러오고, 변경(Create/Update/Remove)될 때마다 즉시 파일에 다시 저장한다.
class JsonOrderRepository : public IOrderRepository
{
public:
    explicit JsonOrderRepository(std::string filePath);

    bool Create(const Order& order) override;
    std::vector<Order> GetAll() const override;
    std::optional<Order> FindById(const std::string& orderId) const override;
    bool Update(const Order& order) override;
    bool Remove(const std::string& orderId) override;

private:
    std::string filePath_;
    std::vector<Order> orders_;

    void Load();
    void Persist() const;

    static Json::Value ToJson(const Order& order);
    static Order FromJson(const Json::Value& value);
};
