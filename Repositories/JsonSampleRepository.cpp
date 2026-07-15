#include "JsonSampleRepository.h"

#include <algorithm>

#include "../Json/JsonIO.h"

JsonSampleRepository::JsonSampleRepository(std::string filePath)
    : filePath_(std::move(filePath))
{
    Load();
}

void JsonSampleRepository::Load()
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

    samples_.clear();
    for (const auto& item : root.Items())
    {
        samples_.push_back(FromJson(item));
    }
}

void JsonSampleRepository::Persist() const
{
    Json::Value root = Json::Value::MakeArray();
    for (const auto& sample : samples_)
    {
        root.Add(ToJson(sample));
    }
    Json::FileIO::WriteAllText(filePath_, root.Dump());
}

Json::Value JsonSampleRepository::ToJson(const Sample& sample)
{
    Json::Value value = Json::Value::MakeObject();
    value.Set("id", Json::Value::MakeString(sample.id));
    value.Set("name", Json::Value::MakeString(sample.name));
    value.Set("avgProductionMinutesPerUnit", Json::Value::MakeNumber(sample.avgProductionMinutesPerUnit));
    value.Set("yield", Json::Value::MakeNumber(sample.yield));
    value.Set("stock", Json::Value::MakeNumber(sample.stock));
    return value;
}

Sample JsonSampleRepository::FromJson(const Json::Value& value)
{
    Sample sample;
    sample.id = value.GetString("id");
    sample.name = value.GetString("name");
    sample.avgProductionMinutesPerUnit = value.GetNumber("avgProductionMinutesPerUnit");
    sample.yield = value.GetNumber("yield", 1.0);
    sample.stock = value.GetInt("stock");
    return sample;
}

bool JsonSampleRepository::Create(const Sample& sample)
{
    if (FindById(sample.id).has_value())
    {
        return false; // 이미 등록된 시료 ID
    }

    samples_.push_back(sample);
    Persist();
    return true;
}

std::vector<Sample> JsonSampleRepository::GetAll() const
{
    return samples_;
}

std::optional<Sample> JsonSampleRepository::FindById(const std::string& id) const
{
    auto it = std::find_if(samples_.begin(), samples_.end(),
        [&id](const Sample& sample) { return sample.id == id; });

    if (it == samples_.end())
    {
        return std::nullopt;
    }
    return *it;
}

bool JsonSampleRepository::Update(const Sample& sample)
{
    auto it = std::find_if(samples_.begin(), samples_.end(),
        [&sample](const Sample& existing) { return existing.id == sample.id; });

    if (it == samples_.end())
    {
        return false;
    }

    *it = sample;
    Persist();
    return true;
}

bool JsonSampleRepository::Remove(const std::string& id)
{
    auto it = std::find_if(samples_.begin(), samples_.end(),
        [&id](const Sample& sample) { return sample.id == id; });

    if (it == samples_.end())
    {
        return false;
    }

    samples_.erase(it);
    Persist();
    return true;
}
