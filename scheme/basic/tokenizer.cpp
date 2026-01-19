#include "tokenizer.h"
#include <cctype>
#include <cstddef>
#include <ios>

ConstantToken Tokenizer::ProcessConstant() {
    std::string num;
    int c = in_->get();
    while (c != kEof && (std::isdigit(c) || ((c == '-' || c == '+') && num.empty()))) {
        num += c;
        c = in_->get();
    }

    if (c == kEof) {
        eof_ = true;
    }

    last_token_size_ = num.size();

    in_->seekg(-1, std::ios_base::cur);

    return ConstantToken(std::stoi(num));
}

SymbolToken Tokenizer::ProcessSymbol() {
    std::string symbol;
    int c = in_->get();
    while (c != kEof && c != '\'' && c != '.' && c != '(' && c != ')' && !std::isspace(c)) {
        symbol += c;
        c = in_->get();
    }

    if (c == kEof) {
        eof_ = true;
    }

    last_token_size_ = symbol.size();

    in_->seekg(-1, std::ios_base::cur);

    return SymbolToken(symbol);
}

void Tokenizer::ProcessSpace() {
    int c = in_->get();
    while (c != kEof && std::isspace(c)) {
        c = in_->get();
    }

    if (c == kEof) {
        eof_ = true;
    }

    in_->seekg(-1, std::ios_base::cur);
}

bool Tokenizer::IsEnd() {
    ProcessSpace();
    return eof_ || in_->eof();
}

void Tokenizer::Next() {
    GetToken();
    in_->seekg(last_token_size_, std::ios_base::cur);
    ProcessSpace();
}

Token Tokenizer::GetToken() {
    ProcessSpace();
    size_t save_pos = in_->tellg();
    int c = in_->get();
    Token token;
    if (c == '\'') {
        last_token_size_ = 1;
        token = QuoteToken();
    } else if (c == '.') {
        last_token_size_ = 1;
        token = DotToken();
    } else if (c == '(') {
        last_token_size_ = 1;
        token = BracketToken::OPEN;
    } else if (c == ')') {
        last_token_size_ = 1;
        token = BracketToken::CLOSE;
    } else if (c == '-') {
        int next = in_->peek();
        in_->seekg(-1, std::ios_base::cur);
        if (std::isdigit(next)) {
            token = ProcessConstant();
        } else {
            token = ProcessSymbol();
        }
    } else if (c == '+') {
        int next = in_->peek();
        in_->seekg(-1, std::ios_base::cur);
        if (std::isdigit(next)) {
            token = ProcessConstant();
        } else {
            token = ProcessSymbol();
        }
    } else if (std::isdigit(c)) {
        in_->seekg(-1, std::ios_base::cur);
        token = ProcessConstant();
    } else {
        in_->seekg(-1, std::ios_base::cur);
        token = ProcessSymbol();
    }

    if (in_->peek() == kEof) {
        eof_ = true;
    }

    in_->seekg(save_pos, std::ios_base::beg);

    return token;
}