#pragma once

#include <string>
#include <vector>

#include "../Json/JsonValue.h"
#include "ISampleRepository.h"

// ISampleRepository의 JSON 파일 기반 구현체.
// 생성 시 파일에서 데이터를 불러오고, 변경(Create/Update/Remove)될 때마다 즉시 파일에 다시 저장한다.
// -> 애플리케이션을 재시작해도 데이터가 유지된다(데이터 영속성).
class JsonSampleRepository : public ISampleRepository
{
public:
    explicit JsonSampleRepository(std::string filePath);

    bool Create(const Sample& sample) override;
    std::vector<Sample> GetAll() const override;
    std::optional<Sample> FindById(const std::string& id) const override;
    bool Update(const Sample& sample) override;
    bool Remove(const std::string& id) override;

private:
    std::string filePath_;
    std::vector<Sample> samples_;

    void Load();
    void Persist() const;

    static Json::Value ToJson(const Sample& sample);
    static Sample FromJson(const Json::Value& value);
};
