#include "DummyOrderGenerator.h"

#include <algorithm>
#include <array>
#include <iomanip>
#include <random>
#include <sstream>

namespace
{
    // 고객 유형 예시 (연구소 / 팹리스 업체 / 대학 연구실 - PDF 배경 설명 참고)
    const std::array<const char*, 8> kCustomerNames = {
        "삼성전자 파운드리", "SK하이닉스", "LG이노텍", "DB하이텍",
        "한국나노기술원", "팹리스벤처 A사", "서울대 반도체연구실", "카이스트 나노공정랩"
    };

    const std::array<OrderStatus, 5> kStatusPool = {
        OrderStatus::Reserved, OrderStatus::Producing, OrderStatus::Confirmed,
        OrderStatus::Released, OrderStatus::Rejected
    };
    // 정상 흐름 상태(RESERVED~RELEASED)가 더 자주 나오고, REJECTED는 드물게 나오도록 가중치를 둔다.
    const std::array<int, 5> kStatusWeights = { 3, 2, 2, 3, 1 };

    int NextOrderSequence(const std::vector<Order>& existingOrders)
    {
        int maxSequence = 0;
        for (const auto& order : existingOrders)
        {
            // "ORD-0001" 형태에서 숫자 부분만 파싱한다.
            if (order.orderId.rfind("ORD-", 0) != 0)
            {
                continue;
            }
            try
            {
                int sequence = std::stoi(order.orderId.substr(4));
                maxSequence = std::max(maxSequence, sequence);
            }
            catch (...)
            {
                // 주문번호 형식이 다르면 무시한다.
            }
        }
        return maxSequence + 1;
    }

    std::string FormatOrderId(int sequence)
    {
        std::ostringstream oss;
        oss << "ORD-" << std::setw(4) << std::setfill('0') << sequence;
        return oss.str();
    }
}

std::vector<Order> DummyOrderGenerator::GenerateBatch(int count, const std::vector<Sample>& availableSamples,
    const std::vector<Order>& existingOrders)
{
    if (availableSamples.empty())
    {
        return {}; // 참조할 시료가 없으면 더미 주문을 만들 수 없다.
    }

    std::random_device seed;
    std::mt19937 rng(seed());
    std::uniform_int_distribution<size_t> samplePick(0, availableSamples.size() - 1);
    std::uniform_int_distribution<size_t> customerPick(0, kCustomerNames.size() - 1);
    std::uniform_int_distribution<int> quantityPick(10, 500);
    std::discrete_distribution<size_t> statusPick(kStatusWeights.begin(), kStatusWeights.end());

    std::vector<Order> result;
    int sequence = NextOrderSequence(existingOrders);

    for (int i = 0; i < count; ++i)
    {
        Order order;
        order.orderId = FormatOrderId(sequence++);
        order.sampleId = availableSamples[samplePick(rng)].id;
        order.customerName = kCustomerNames[customerPick(rng)];
        order.quantity = quantityPick(rng);
        order.status = kStatusPool[statusPick(rng)];

        result.push_back(order);
    }

    return result;
}
