#include <Windows.h>

#include <iostream>

#include "Generators/DummyOrderGenerator.h"
#include "Generators/DummySampleGenerator.h"
#include "Repositories/JsonOrderRepository.h"
#include "Repositories/JsonSampleRepository.h"
#include "Views/ConsoleView.h"

// Dummy 데이터 생성 Tool PoC
//
// DataPersistence PoC와 동일한 JSON 저장소(Repository)를 사용해, 무작위로 생성한
// 더미 시료/주문 데이터를 기존 데이터에 "추가"한다. 기존 데이터를 덮어쓰지 않고
// ID/주문번호가 겹치지 않도록 이어서 생성하는 것이 핵심이다.

namespace
{
    void GenerateSamples(JsonSampleRepository& sampleRepository)
    {
        int count = ConsoleView::ReadInt("생성할 더미 시료 개수 > ");
        if (count <= 0)
        {
            ConsoleView::PrintError("1개 이상 입력해주세요.");
            return;
        }

        auto dummies = DummySampleGenerator::GenerateBatch(count, sampleRepository.GetAll());

        int created = 0;
        for (const auto& sample : dummies)
        {
            if (sampleRepository.Create(sample))
            {
                ++created;
                std::cout << "  + " << sample.id << " | " << sample.name << " | 평균생산시간 "
                    << sample.avgProductionMinutesPerUnit << "분 | 수율 " << sample.yield
                    << " | 재고 " << sample.stock << " ea\n";
            }
        }

        ConsoleView::PrintLine("더미 시료 " + std::to_string(created) + "건을 저장소에 추가했습니다.");
    }

    void GenerateOrders(JsonSampleRepository& sampleRepository, JsonOrderRepository& orderRepository)
    {
        const auto samples = sampleRepository.GetAll();
        if (samples.empty())
        {
            ConsoleView::PrintError("등록된 시료가 없습니다. 먼저 더미 시료를 생성해주세요.");
            return;
        }

        int count = ConsoleView::ReadInt("생성할 더미 주문 개수 > ");
        if (count <= 0)
        {
            ConsoleView::PrintError("1개 이상 입력해주세요.");
            return;
        }

        auto dummies = DummyOrderGenerator::GenerateBatch(count, samples, orderRepository.GetAll());

        int created = 0;
        for (const auto& order : dummies)
        {
            if (orderRepository.Create(order))
            {
                ++created;
                std::cout << "  + " << order.orderId << " | " << order.sampleId << " | "
                    << order.customerName << " | " << order.quantity << " ea | "
                    << ToString(order.status) << "\n";
            }
        }

        ConsoleView::PrintLine("더미 주문 " + std::to_string(created) + "건을 저장소에 추가했습니다.");
    }

    void ShowSummary(const JsonSampleRepository& sampleRepository, const JsonOrderRepository& orderRepository)
    {
        const auto samples = sampleRepository.GetAll();
        const auto orders = orderRepository.GetAll();

        int totalStock = 0;
        for (const auto& sample : samples)
        {
            totalStock += sample.stock;
        }

        ConsoleView::PrintLine("현재 시료 " + std::to_string(samples.size()) + "종 (총 재고 "
            + std::to_string(totalStock) + " ea), 주문 " + std::to_string(orders.size()) + "건 저장되어 있습니다.");
    }

    void ShowMenu()
    {
        ConsoleView::PrintLine("[1] 더미 시료 생성   [2] 더미 주문 생성   [3] 현재 데이터 현황   [0] 종료");
    }
}

int main(int argc, char** argv)
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    std::string dataDir = (argc > 1) ? argv[1] : "data";
    JsonSampleRepository sampleRepository(dataDir + "/samples.json");
    JsonOrderRepository orderRepository(dataDir + "/orders.json");

    while (true)
    {
        ConsoleView::PrintTitle("Dummy 데이터 생성 Tool");
        ShowSummary(sampleRepository, orderRepository);
        ConsoleView::PrintDivider();
        ShowMenu();
        int choice = ConsoleView::ReadInt("선택 > ");

        switch (choice)
        {
        case 1: GenerateSamples(sampleRepository); break;
        case 2: GenerateOrders(sampleRepository, orderRepository); break;
        case 3: ShowSummary(sampleRepository, orderRepository); break;
        case 0: return 0;
        default: ConsoleView::PrintError("올바른 번호를 선택해주세요."); break;
        }
    }
}
