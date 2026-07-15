#pragma once

#include <vector>

#include "../Models/Sample.h"

// 테스트용 더미 시료 데이터를 생성한다.
// 기존에 저장된 시료 목록을 참고하여 ID(S-XXX)가 겹치지 않도록 다음 번호부터 이어서 생성한다.
class DummySampleGenerator
{
public:
    static std::vector<Sample> GenerateBatch(int count, const std::vector<Sample>& existingSamples);
};
