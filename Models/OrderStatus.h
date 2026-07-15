#pragma once

#include <string>

// 주문 상태
// RESERVED  : 주문 접수
// REJECTED  : 주문 거절
// PRODUCING : 주문 승인 완료 및 재고 부족으로 생산 중
// CONFIRMED : 주문 승인 완료 및 출고 대기 중
// RELEASED  : 출고 완료
enum class OrderStatus
{
    Reserved,
    Rejected,
    Producing,
    Confirmed,
    Released
};

inline const char* ToString(OrderStatus status)
{
    switch (status)
    {
    case OrderStatus::Reserved:  return "RESERVED";
    case OrderStatus::Rejected:  return "REJECTED";
    case OrderStatus::Producing: return "PRODUCING";
    case OrderStatus::Confirmed: return "CONFIRMED";
    case OrderStatus::Released:  return "RELEASED";
    }
    return "UNKNOWN";
}

// JSON 등 텍스트 저장소에서 불러온 문자열을 OrderStatus로 복원한다.
// 알 수 없는 값이면 RESERVED로 대체한다.
inline OrderStatus OrderStatusFromString(const std::string& text)
{
    if (text == "REJECTED")  return OrderStatus::Rejected;
    if (text == "PRODUCING") return OrderStatus::Producing;
    if (text == "CONFIRMED") return OrderStatus::Confirmed;
    if (text == "RELEASED")  return OrderStatus::Released;
    return OrderStatus::Reserved;
}
