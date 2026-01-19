#pragma once

#include <variant>
#include <optional>
#include <istream>

const char kEof = -1;

struct SymbolToken {
    std::string name;

    SymbolToken() = default;
    SymbolToken(const std::string name) : name(name) {
    }

    bool operator==(const SymbolToken& other) const {
        return name == other.name;
    }
};

struct QuoteToken {
    bool operator==(const QuoteToken&) const {
        return true;
    }
};

struct DotToken {
    bool operator==(const DotToken&) const {
        return true;
    }
};

enum class BracketToken { OPEN, CLOSE };

struct ConstantToken {
    int64_t value;

    ConstantToken() = default;
    ConstantToken(int64_t value) : value(value) {
    }

    bool operator==(const ConstantToken& other) const {
        return value == other.value;
    }
};

using Token = std::variant<ConstantToken, BracketToken, SymbolToken, QuoteToken, DotToken>;

class Tokenizer {
public:
    Tokenizer(std::istream* in) : in_(in) {
    }

    bool IsEnd();

    void Next();

    Token GetToken();

private:
    ConstantToken ProcessConstant();
    SymbolToken ProcessSymbol();
    void ProcessSpace();
    size_t last_token_size_ = 0;
    bool eof_ = false;
    std::istream* in_;
};