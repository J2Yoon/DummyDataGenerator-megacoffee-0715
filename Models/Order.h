#pragma once

#include <string>

#include "OrderStatus.h"

// 주문(Order) : 데이터 영속성 CRUD 대상이 되는 기본 엔티티.
struct Order
{
    std::string orderId;                    // 주문번호 (예: ORD-0001)
    std::string sampleId;                   // 대상 시료 ID
    std::string customerName;               // 고객명
    int quantity = 0;                       // 주문 수량
    OrderStatus status = OrderStatus::Reserved;
};
