#pragma once

#include <string>
#include <utility>
#include <vector>

namespace Json
{
    enum class Type
    {
        Null,
        Boolean,
        Number,
        String,
        Array,
        Object
    };

    // 외부 라이브러리 의존성 없이 데이터 영속성 PoC의 직렬화/역직렬화를 검증하기 위한
    // 최소 기능의 자체 JSON 값 표현.
    class Value
    {
    public:
        Value();

        static Value MakeNull();
        static Value MakeBool(bool value);
        static Value MakeNumber(double value);
        static Value MakeString(std::string value);
        static Value MakeArray();
        static Value MakeObject();

        Type GetType() const;
        bool IsNull() const;
        bool IsArray() const;
        bool IsObject() const;

        bool AsBool(bool defaultValue = false) const;
        double AsNumber(double defaultValue = 0.0) const;
        int AsInt(int defaultValue = 0) const;
        std::string AsString(const std::string& defaultValue = "") const;

        // Array 전용
        void Add(Value value);
        const std::vector<Value>& Items() const;

        // Object 전용
        void Set(const std::string& key, Value value);
        const Value* Find(const std::string& key) const;
        std::string GetString(const std::string& key, const std::string& defaultValue = "") const;
        double GetNumber(const std::string& key, double defaultValue = 0.0) const;
        int GetInt(const std::string& key, int defaultValue = 0) const;
        bool GetBool(const std::string& key, bool defaultValue = false) const;

        // 들여쓰기 포함 JSON 문자열로 직렬화한다.
        std::string Dump(int indent = 2) const;

        // JSON 문자열을 파싱한다. 실패 시 false를 반환한다.
        static bool Parse(const std::string& text, Value& outValue);

    private:
        Type type_ = Type::Null;
        bool boolValue_ = false;
        double numberValue_ = 0.0;
        std::string stringValue_;
        std::vector<Value> arrayValue_;
        std::vector<std::pair<std::string, Value>> objectValue_;

        void DumpTo(std::string& out, int indent, int currentDepth) const;
    };
}
