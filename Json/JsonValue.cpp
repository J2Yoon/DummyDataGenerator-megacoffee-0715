#include "JsonValue.h"

#include <cctype>
#include <iomanip>
#include <sstream>

namespace Json
{
    Value::Value() = default;

    Value Value::MakeNull()
    {
        return Value();
    }

    Value Value::MakeBool(bool value)
    {
        Value v;
        v.type_ = Type::Boolean;
        v.boolValue_ = value;
        return v;
    }

    Value Value::MakeNumber(double value)
    {
        Value v;
        v.type_ = Type::Number;
        v.numberValue_ = value;
        return v;
    }

    Value Value::MakeString(std::string value)
    {
        Value v;
        v.type_ = Type::String;
        v.stringValue_ = std::move(value);
        return v;
    }

    Value Value::MakeArray()
    {
        Value v;
        v.type_ = Type::Array;
        return v;
    }

    Value Value::MakeObject()
    {
        Value v;
        v.type_ = Type::Object;
        return v;
    }

    Type Value::GetType() const { return type_; }
    bool Value::IsNull() const { return type_ == Type::Null; }
    bool Value::IsArray() const { return type_ == Type::Array; }
    bool Value::IsObject() const { return type_ == Type::Object; }

    bool Value::AsBool(bool defaultValue) const
    {
        return type_ == Type::Boolean ? boolValue_ : defaultValue;
    }

    double Value::AsNumber(double defaultValue) const
    {
        return type_ == Type::Number ? numberValue_ : defaultValue;
    }

    int Value::AsInt(int defaultValue) const
    {
        return type_ == Type::Number ? static_cast<int>(numberValue_) : defaultValue;
    }

    std::string Value::AsString(const std::string& defaultValue) const
    {
        return type_ == Type::String ? stringValue_ : defaultValue;
    }

    void Value::Add(Value value)
    {
        type_ = Type::Array;
        arrayValue_.push_back(std::move(value));
    }

    const std::vector<Value>& Value::Items() const
    {
        return arrayValue_;
    }

    void Value::Set(const std::string& key, Value value)
    {
        type_ = Type::Object;
        for (auto& pair : objectValue_)
        {
            if (pair.first == key)
            {
                pair.second = std::move(value);
                return;
            }
        }
        objectValue_.emplace_back(key, std::move(value));
    }

    const Value* Value::Find(const std::string& key) const
    {
        for (const auto& pair : objectValue_)
        {
            if (pair.first == key)
            {
                return &pair.second;
            }
        }
        return nullptr;
    }

    std::string Value::GetString(const std::string& key, const std::string& defaultValue) const
    {
        const Value* found = Find(key);
        return found != nullptr ? found->AsString(defaultValue) : defaultValue;
    }

    double Value::GetNumber(const std::string& key, double defaultValue) const
    {
        const Value* found = Find(key);
        return found != nullptr ? found->AsNumber(defaultValue) : defaultValue;
    }

    int Value::GetInt(const std::string& key, int defaultValue) const
    {
        const Value* found = Find(key);
        return found != nullptr ? found->AsInt(defaultValue) : defaultValue;
    }

    bool Value::GetBool(const std::string& key, bool defaultValue) const
    {
        const Value* found = Find(key);
        return found != nullptr ? found->AsBool(defaultValue) : defaultValue;
    }

    namespace
    {
        void AppendEscapedString(std::string& out, const std::string& text)
        {
            out += '"';
            for (char ch : text)
            {
                switch (ch)
                {
                case '"':  out += "\\\""; break;
                case '\\': out += "\\\\"; break;
                case '\n': out += "\\n"; break;
                case '\r': out += "\\r"; break;
                case '\t': out += "\\t"; break;
                default:   out += ch; break;
                }
            }
            out += '"';
        }

        void AppendNumber(std::string& out, double value)
        {
            if (value == static_cast<long long>(value))
            {
                out += std::to_string(static_cast<long long>(value));
                return;
            }

            std::ostringstream oss;
            oss << std::setprecision(15) << value;
            out += oss.str();
        }
    }

    void Value::DumpTo(std::string& out, int indent, int currentDepth) const
    {
        const std::string pad(static_cast<size_t>(indent) * static_cast<size_t>(currentDepth + 1), ' ');
        const std::string closePad(static_cast<size_t>(indent) * static_cast<size_t>(currentDepth), ' ');

        switch (type_)
        {
        case Type::Null:
            out += "null";
            break;
        case Type::Boolean:
            out += boolValue_ ? "true" : "false";
            break;
        case Type::Number:
            AppendNumber(out, numberValue_);
            break;
        case Type::String:
            AppendEscapedString(out, stringValue_);
            break;
        case Type::Array:
            if (arrayValue_.empty())
            {
                out += "[]";
                break;
            }
            out += "[\n";
            for (size_t i = 0; i < arrayValue_.size(); ++i)
            {
                out += pad;
                arrayValue_[i].DumpTo(out, indent, currentDepth + 1);
                if (i + 1 < arrayValue_.size())
                {
                    out += ",";
                }
                out += "\n";
            }
            out += closePad + "]";
            break;
        case Type::Object:
            if (objectValue_.empty())
            {
                out += "{}";
                break;
            }
            out += "{\n";
            for (size_t i = 0; i < objectValue_.size(); ++i)
            {
                out += pad;
                AppendEscapedString(out, objectValue_[i].first);
                out += ": ";
                objectValue_[i].second.DumpTo(out, indent, currentDepth + 1);
                if (i + 1 < objectValue_.size())
                {
                    out += ",";
                }
                out += "\n";
            }
            out += closePad + "}";
            break;
        }
    }

    std::string Value::Dump(int indent) const
    {
        std::string result;
        DumpTo(result, indent, 0);
        return result;
    }

    namespace
    {
        // 최소 기능의 재귀 하강(recursive-descent) JSON 파서.
        class Parser
        {
        public:
            explicit Parser(const std::string& text) : text_(text) {}

            bool ParseValue(Value& outValue)
            {
                SkipWhitespace();
                if (pos_ >= text_.size())
                {
                    return false;
                }

                char ch = text_[pos_];
                if (ch == '{') return ParseObject(outValue);
                if (ch == '[') return ParseArray(outValue);
                if (ch == '"') return ParseString(outValue);
                if (ch == 't' || ch == 'f') return ParseBool(outValue);
                if (ch == 'n') return ParseNull(outValue);
                return ParseNumber(outValue);
            }

        private:
            const std::string& text_;
            size_t pos_ = 0;

            void SkipWhitespace()
            {
                while (pos_ < text_.size() && std::isspace(static_cast<unsigned char>(text_[pos_])))
                {
                    ++pos_;
                }
            }

            bool Consume(char expected)
            {
                SkipWhitespace();
                if (pos_ < text_.size() && text_[pos_] == expected)
                {
                    ++pos_;
                    return true;
                }
                return false;
            }

            bool ParseObject(Value& outValue)
            {
                if (!Consume('{'))
                {
                    return false;
                }

                outValue = Value::MakeObject();
                SkipWhitespace();
                if (Consume('}'))
                {
                    return true;
                }

                while (true)
                {
                    SkipWhitespace();
                    Value keyValue;
                    if (!ParseString(keyValue))
                    {
                        return false;
                    }
                    if (!Consume(':'))
                    {
                        return false;
                    }

                    Value childValue;
                    if (!ParseValue(childValue))
                    {
                        return false;
                    }
                    outValue.Set(keyValue.AsString(), std::move(childValue));

                    SkipWhitespace();
                    if (Consume(','))
                    {
                        continue;
                    }
                    return Consume('}');
                }
            }

            bool ParseArray(Value& outValue)
            {
                if (!Consume('['))
                {
                    return false;
                }

                outValue = Value::MakeArray();
                SkipWhitespace();
                if (Consume(']'))
                {
                    return true;
                }

                while (true)
                {
                    Value itemValue;
                    if (!ParseValue(itemValue))
                    {
                        return false;
                    }
                    outValue.Add(std::move(itemValue));

                    SkipWhitespace();
                    if (Consume(','))
                    {
                        continue;
                    }
                    return Consume(']');
                }
            }

            bool ParseString(Value& outValue)
            {
                if (!Consume('"'))
                {
                    return false;
                }

                std::string result;
                while (pos_ < text_.size() && text_[pos_] != '"')
                {
                    char ch = text_[pos_++];
                    if (ch == '\\' && pos_ < text_.size())
                    {
                        char escapeChar = text_[pos_++];
                        switch (escapeChar)
                        {
                        case '"':  result += '"'; break;
                        case '\\': result += '\\'; break;
                        case '/':  result += '/'; break;
                        case 'n':  result += '\n'; break;
                        case 'r':  result += '\r'; break;
                        case 't':  result += '\t'; break;
                        default:   result += escapeChar; break;
                        }
                    }
                    else
                    {
                        result += ch;
                    }
                }

                if (pos_ >= text_.size())
                {
                    return false; // 닫는 따옴표를 찾지 못함
                }
                ++pos_; // 닫는 '"' 소비

                outValue = Value::MakeString(result);
                return true;
            }

            bool ParseBool(Value& outValue)
            {
                if (text_.compare(pos_, 4, "true") == 0)
                {
                    pos_ += 4;
                    outValue = Value::MakeBool(true);
                    return true;
                }
                if (text_.compare(pos_, 5, "false") == 0)
                {
                    pos_ += 5;
                    outValue = Value::MakeBool(false);
                    return true;
                }
                return false;
            }

            bool ParseNull(Value& outValue)
            {
                if (text_.compare(pos_, 4, "null") == 0)
                {
                    pos_ += 4;
                    outValue = Value::MakeNull();
                    return true;
                }
                return false;
            }

            bool ParseNumber(Value& outValue)
            {
                size_t start = pos_;
                if (pos_ < text_.size() && (text_[pos_] == '-' || text_[pos_] == '+'))
                {
                    ++pos_;
                }
                while (pos_ < text_.size() &&
                    (std::isdigit(static_cast<unsigned char>(text_[pos_])) || text_[pos_] == '.'
                        || text_[pos_] == 'e' || text_[pos_] == 'E' || text_[pos_] == '+' || text_[pos_] == '-'))
                {
                    ++pos_;
                }

                if (pos_ == start)
                {
                    return false;
                }

                try
                {
                    outValue = Value::MakeNumber(std::stod(text_.substr(start, pos_ - start)));
                }
                catch (...)
                {
                    return false;
                }
                return true;
            }
        };
    }

    bool Value::Parse(const std::string& text, Value& outValue)
    {
        Parser parser(text);
        return parser.ParseValue(outValue);
    }
}
