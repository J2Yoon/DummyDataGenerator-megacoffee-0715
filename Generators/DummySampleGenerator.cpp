#include "DummySampleGenerator.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <iomanip>
#include <random>
#include <sstream>

namespace
{
    // 반도체 시료명에 쓰일 소재/공정 접두어와 규격 접미어 (PDF 예시 UI를 참고한 조합)
    const std::array<const char*, 8> kMaterialPrefixes = {
        "실리콘 웨이퍼", "GaN 에피텍셜", "SiC 파워기판", "산화막 웨이퍼",
        "포토레지스트", "질화막 웨이퍼", "사파이어 기판", "게르마늄 웨이퍼"
    };
    const std::array<const char*, 4> kSizeSuffixes = { "-4인치", "-6인치", "-8인치", "-12인치" };

    int NextSampleSequence(const std::vector<Sample>& existingSamples)
    {
        int maxSequence = 0;
        for (const auto& sample : existingSamples)
        {
            // "S-001" 형태에서 숫자 부분만 파싱한다.
            if (sample.id.rfind("S-", 0) != 0)
            {
                continue;
            }
            try
            {
                int sequence = std::stoi(sample.id.substr(2));
                maxSequence = std::max(maxSequence, sequence);
            }
            catch (...)
            {
                // ID 형식이 다르면 무시한다.
            }
        }
        return maxSequence + 1;
    }

    std::string FormatSampleId(int sequence)
    {
        std::ostringstream oss;
        oss << "S-" << std::setw(3) << std::setfill('0') << sequence;
        return oss.str();
    }
}

std::vector<Sample> DummySampleGenerator::GenerateBatch(int count, const std::vector<Sample>& existingSamples)
{
    std::random_device seed;
    std::mt19937 rng(seed());
    std::uniform_int_distribution<size_t> materialPick(0, kMaterialPrefixes.size() - 1);
    std::uniform_int_distribution<size_t> sizePick(0, kSizeSuffixes.size() - 1);
    std::uniform_real_distribution<double> productionTimePick(0.2, 1.2);
    std::uniform_real_distribution<double> yieldPick(0.70, 0.99);
    std::uniform_int_distribution<int> stockPick(0, 600);

    std::vector<Sample> result;
    int sequence = NextSampleSequence(existingSamples);

    for (int i = 0; i < count; ++i)
    {
        Sample sample;
        sample.id = FormatSampleId(sequence++);
        sample.name = std::string(kMaterialPrefixes[materialPick(rng)]) + kSizeSuffixes[sizePick(rng)];
        sample.avgProductionMinutesPerUnit = std::round(productionTimePick(rng) * 10.0) / 10.0;
        sample.yield = std::round(yieldPick(rng) * 100.0) / 100.0;
        sample.stock = stockPick(rng);

        result.push_back(sample);
    }

    return result;
}
