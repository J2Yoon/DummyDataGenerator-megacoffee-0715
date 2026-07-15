#include "JsonOrderRepository.h"

#include <algorithm>

#include "../Json/JsonIO.h"

JsonOrderRepository::JsonOrderRepository(std::string filePath)
    : filePath_(std::move(filePath))
{
    Load();
}

void JsonOrderRepository::Load()
{
    auto text = Json::FileIO::ReadAllText(filePath_);
    if (!text.has_value())
    {
        return; // 파일이 없으면 빈 목록으로 시작 (최초 실행)
    }

    Json::Value root;
    if (!Json::Value::Parse(*text, root) || !root.IsArray())
    {
        return;
    }

    orders_.clear();
    for (const auto& item : root.Items())
    {
        orders_.push_back(FromJson(item));
    }
}

void JsonOrderRepository::Persist() const
{
    Json::Value root = Json::Value::MakeArray();
    for (const auto& order : orders_)
    {
        root.Add(ToJson(order));
    }
    Json::FileIO::WriteAllText(filePath_, root.Dump());
}

Json::Value JsonOrderRepository::ToJson(const Order& order)
{
    Json::Value value = Json::Value::MakeObject();
    value.Set("orderId", Json::Value::MakeString(order.orderId));
    value.Set("sampleId", Json::Value::MakeString(order.sampleId));
    value.Set("customerName", Json::Value::MakeString(order.customerName));
    value.Set("quantity", Json::Value::MakeNumber(order.quantity));
    value.Set("status", Json::Value::MakeString(ToString(order.status)));
    return value;
}

Order JsonOrderRepository::FromJson(const Json::Value& value)
{
    Order order;
    order.orderId = value.GetString("orderId");
    order.sampleId = value.GetString("sampleId");
    order.customerName = value.GetString("customerName");
    order.quantity = value.GetInt("quantity");
    order.status = OrderStatusFromString(value.GetString("status"));
    return order;
}

bool JsonOrderRepository::Create(const Order& order)
{
    if (FindById(order.orderId).has_value())
    {
        return false; // 이미 존재하는 주문번호
    }

    orders_.push_back(order);
    Persist();
    return true;
}

std::vector<Order> JsonOrderRepository::GetAll() const
{
    return orders_;
}

std::optional<Order> JsonOrderRepository::FindById(const std::string& orderId) const
{
    auto it = std::find_if(orders_.begin(), orders_.end(),
        [&orderId](const Order& order) { return order.orderId == orderId; });

    if (it == orders_.end())
    {
        return std::nullopt;
    }
    return *it;
}

bool JsonOrderRepository::Update(const Order& order)
{
    auto it = std::find_if(orders_.begin(), orders_.end(),
        [&order](const Order& existing) { return existing.orderId == order.orderId; });

    if (it == orders_.end())
    {
        return false;
    }

    *it = order;
    Persist();
    return true;
}

bool JsonOrderRepository::Remove(const std::string& orderId)
{
    auto it = std::find_if(orders_.begin(), orders_.end(),
        [&orderId](const Order& order) { return order.orderId == orderId; });

    if (it == orders_.end())
    {
        return false;
    }

    orders_.erase(it);
    Persist();
    return true;
}
