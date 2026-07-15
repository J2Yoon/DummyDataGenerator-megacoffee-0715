#pragma once

#include <vector>

#include "../Models/Order.h"
#include "../Models/Sample.h"

// 테스트용 더미 주문 데이터를 생성한다.
// 기존 주문 목록을 참고하여 주문번호(ORD-XXXX)가 겹치지 않도록 다음 번호부터 이어서 생성하고,
// 등록되어 있는 시료 중에서 무작위로 골라 주문을 채운다.
class DummyOrderGenerator
{
public:
    static std::vector<Order> GenerateBatch(int count, const std::vector<Sample>& availableSamples,
        const std::vector<Order>& existingOrders);
};
