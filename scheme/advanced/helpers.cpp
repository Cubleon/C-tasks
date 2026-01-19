#include "helpers.h"
#include <memory>
#include "object.h"

std::vector<std::shared_ptr<Object>> GetVector(std::shared_ptr<Object> root) {
    std::vector<std::shared_ptr<Object>> v;
    if (!Is<Cell>(root)) {
        return {root};
    }
    while (root) {
        if (!Is<Cell>(root)) {
            v.push_back(root);
            break;
        }
        v.push_back(As<Cell>(root)->GetFirst());
        root = As<Cell>(root)->GetSecond();
    }

    return v;
}

bool IsBooleanSymbol(std::shared_ptr<Object> obj) {
    return Is<Symbol>(obj) && (As<Symbol>(obj)->GetName() == "#f" || As<Symbol>(obj)->GetName() == "#t");
}

std::string SymbolName(std::shared_ptr<Object> obj) {
    return As<Symbol>(obj)->GetName();
}

int64_t NumberValue(std::shared_ptr<Object> obj) {
    return As<Number>(obj)->GetValue();
}

bool IsVar(std::shared_ptr<Object> obj, Vars& vars) {
    return Is<Symbol>(obj) && !IsBooleanSymbol(obj) && vars.contains(SymbolName(obj));
}