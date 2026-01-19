#include "parser.h"
#include <cstddef>
#include <memory>
#include <variant>
#include <vector>
#include "error.h"
#include "object.h"
#include "tokenizer.h"

#include <iostream>

std::shared_ptr<Object> Read(Tokenizer* tokenizer) {
    if (tokenizer->IsEnd()) {
        throw SyntaxError("");
    }

    Token cur = tokenizer->GetToken();
    tokenizer->Next();

    if (ConstantToken* token = std::get_if<ConstantToken>(&cur)) {
        return std::make_shared<Number>(token->value);
    }

    if (SymbolToken* token = std::get_if<SymbolToken>(&cur)) {
        return std::make_shared<Symbol>(token->name);
    }

    if (BracketToken* token = std::get_if<BracketToken>(&cur)) {
        if (*token == BracketToken::OPEN) {
            return ReadList(tokenizer);
        }

        if (*token == BracketToken::CLOSE) {
            return std::make_shared<Symbol>(")");
        }
    }

    if (std::get_if<DotToken>(&cur)) {
        return std::make_shared<Symbol>(".");
    }

    if (std::get_if<QuoteToken>(&cur)) {
        return std::make_shared<Cell>(std::make_shared<Symbol>("quote"),
                                      std::make_shared<Cell>(Read(tokenizer), nullptr));
    }

    return nullptr;
}

std::shared_ptr<Object> ReadList(Tokenizer* tokenizer) {
    std::shared_ptr<Object> cur = Read(tokenizer);
    std::vector<std::shared_ptr<Object>> objects;

    while (!Is<Symbol>(cur) || As<Symbol>(cur)->GetName() != ")") {
        objects.emplace_back(cur);
        cur = Read(tokenizer);
    }

    return CreateRoot(objects, 0);
}

std::shared_ptr<Object> CreateRoot(const std::vector<std::shared_ptr<Object>>& objects,
                                   size_t pos) {
    if (pos == objects.size()) {
        return nullptr;
    }
    if (Is<Symbol>(objects[pos]) && As<Symbol>(objects[pos])->GetName() == ".") {
        if (pos + 2 != objects.size() || pos == 0) {
            throw SyntaxError("");
        }
        return objects[pos + 1];
    }
    return std::make_shared<Cell>(objects[pos], CreateRoot(objects, pos + 1));
}