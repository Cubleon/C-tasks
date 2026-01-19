#include "functions.h"
#include <memory>
#include "error.h"
#include "helpers.h"
#include "object.h"

std::shared_ptr<Object> IsBoolean::Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) {
    std::vector<std::shared_ptr<Object>> objects = GetVector(obj);
    if (objects.size() != 1) {
        throw RuntimeError("");
    }
    if (IsBooleanSymbol(objects[0])) {
        return std::make_shared<Symbol>("#t");
    } else {
        return std::make_shared<Symbol>("#f");
    }
}
std::shared_ptr<Object> IsBoolean::Empty() {
    throw RuntimeError("");
    return nullptr;
}
std::string IsBoolean::GetName() {
    return "boolean?";
}

std::shared_ptr<Object> IsNumber::Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) {
    std::vector<std::shared_ptr<Object>> objects = GetVector(obj);
    if (objects.size() != 1) {
        throw RuntimeError("");
    }
    if (Is<Number>(objects[0])) {
        return std::make_shared<Symbol>("#t");
    } else {
        return std::make_shared<Symbol>("#f");
    }
}
std::shared_ptr<Object> IsNumber::Empty() {
    throw RuntimeError("");
    return nullptr;
}

std::string IsNumber::GetName() {
    return "number?";
}

std::shared_ptr<Object> IsPair::Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) {
    std::vector<std::shared_ptr<Object>> objects = GetVector(obj);
    if (objects.size() != 1) {
        throw RuntimeError("");
    }
    if (!Is<Cell>(objects[0]) && objects[0]) {
        throw RuntimeError("");
    }

    std::vector<std::shared_ptr<Object>> elems = GetVector(objects[0]);

    if (elems.size() != 2) {
        return std::make_shared<Symbol>("#f");
    } else {
        return std::make_shared<Symbol>("#t");
    }

    return nullptr;
}

std::shared_ptr<Object> IsPair::Empty() {
    throw RuntimeError("");
    return nullptr;
}

std::string IsPair::GetName() {
    return "pair?";
}

std::shared_ptr<Object> IsNull::Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&)  {
    std::vector<std::shared_ptr<Object>> objects = GetVector(obj);
    if (objects.size() != 1) {
        throw RuntimeError("");
    }
    if (objects[0]) {
        return std::make_shared<Symbol>("#f");
    }
    return std::make_shared<Symbol>("#t");
}

std::shared_ptr<Object> IsNull::Empty()  {
    throw RuntimeError("");
    return nullptr;
}

std::string IsNull::GetName()  {
    return "null?";
}


std::shared_ptr<Object> IsList::Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&)  {
    std::vector<std::shared_ptr<Object>> objects = GetVector(obj);
    if (objects.size() != 1) {
        throw RuntimeError("");
    }
    std::shared_ptr<Object> root = objects[0];
    while (root) {
        if (!Is<Cell>(root)) {
            return std::make_shared<Symbol>("#f");
        }
        root = As<Cell>(root)->GetSecond();
    }

    return std::make_shared<Symbol>("#t");
}

std::shared_ptr<Object> IsList::Empty()  {
    throw RuntimeError("");
    return nullptr;
}

std::string IsList::GetName()  {
    return "list?";
}

std::shared_ptr<Object> ToList::Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&)  {
    return obj;
}

std::shared_ptr<Object> ToList::Empty()  {
    return nullptr;
}

std::string ToList::GetName()  {
    return "list";
}

std::shared_ptr<Object> ListRef::Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&)  {
    std::vector<std::shared_ptr<Object>> objects = GetVector(obj);
    if (objects.size() != 2) {
        throw RuntimeError("");
    }

    if (!Is<Cell>(objects[0]) || !Is<Number>(objects[1])) {
        throw RuntimeError("");
    }

    std::vector<std::shared_ptr<Object>> elems = GetVector(objects[0]);
    int64_t ind = As<Number>(objects[1])->GetValue();

    if (ind < 0 || static_cast<size_t>(ind) >= elems.size()) {
        throw RuntimeError("");
    }

    return elems[ind];
}

std::shared_ptr<Object> ListRef::Empty()  {
    throw RuntimeError("");
    return nullptr;
}

std::string ListRef::GetName()  {
    return "list-ref";
}

std::shared_ptr<Object> ListTail::Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&)  {
    std::vector<std::shared_ptr<Object>> objects = GetVector(obj);
    if (objects.size() != 2) {
        throw RuntimeError("");
    }

    if (!Is<Cell>(objects[0]) || !Is<Number>(objects[1])) {
        throw RuntimeError("");
    }

    std::shared_ptr<Object> root = objects[0];
    std::vector<std::shared_ptr<Object>> elems = GetVector(root);
    int64_t ind = As<Number>(objects[1])->GetValue();

    if (ind < 0 || static_cast<size_t>(ind) > elems.size()) {
        throw RuntimeError("");
    }

    int64_t cnt = 0;
    while (root && cnt < ind) {
        root = As<Cell>(root)->GetSecond();
        ++cnt;
    }
    return root;
}

std::shared_ptr<Object> ListTail::Empty()  {
    throw RuntimeError("");
    return nullptr;
}

std::string ListTail::GetName()  {
    return "list-tail";
}

std::shared_ptr<Object> Cons::Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&)  {
    std::vector<std::shared_ptr<Object>> objects = GetVector(obj);
    if (objects.size() != 2) {
        throw RuntimeError("");
    }

    return std::make_shared<Cell>(objects[0], objects[1]);
}

std::shared_ptr<Object> Cons::Empty()  {
    throw RuntimeError("");
    return nullptr;
}

std::string Cons::GetName()  {
    return "cons";
}

std::shared_ptr<Object> Car::Evaluate(std::shared_ptr<Object> obj, Vars& vars, Interpreter&)  {
    std::vector<std::shared_ptr<Object>> objects = GetVector(obj);
    if (objects.size() != 1) {
        throw RuntimeError("");
    }

    if (Is<Symbol>(objects[0]) && !IsBooleanSymbol(objects[0])) {
        if (!IsVar(objects[0], vars)) {
            throw NameError("");
        }
        return As<Cell>(vars[SymbolName(objects[0])])->GetFirst();
    }

    if (!Is<Cell>(objects[0])) {
        throw RuntimeError("");
    }

    return As<Cell>(objects[0])->GetFirst();
}

std::shared_ptr<Object> Car::Empty()  {
    throw RuntimeError("");
    return nullptr;
}

std::string Car::GetName()  {
    return "car";
}

std::shared_ptr<Object> Cdr::Evaluate(std::shared_ptr<Object> obj, Vars& vars, Interpreter&)  {
    std::vector<std::shared_ptr<Object>> objects = GetVector(obj);
    if (objects.size() != 1) {
        throw RuntimeError("");
    }

    if (Is<Symbol>(objects[0]) && !IsBooleanSymbol(objects[0])) {
        if (!IsVar(objects[0], vars)) {
            throw NameError("");
        }
        return As<Cell>(vars[SymbolName(objects[0])])->GetSecond();
    }

    if (!Is<Cell>(objects[0])) {
        throw RuntimeError("");
    }

    return As<Cell>(objects[0])->GetSecond();
}

std::shared_ptr<Object> Cdr::Empty()  {
    throw RuntimeError("");
    return nullptr;
}

std::string Cdr::GetName()  {
    return "cdr";
}

std::shared_ptr<Object> Not::Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&)  {
    std::vector<std::shared_ptr<Object>> objects = GetVector(obj);
    if (objects.size() != 1) {
        throw RuntimeError("");
    }
    if (Is<Symbol>(objects[0]) && As<Symbol>(objects[0])->GetName() == "#f") {
        return std::make_shared<Symbol>("#t");
    } else {
        return std::make_shared<Symbol>("#f");
    }
}

std::shared_ptr<Object> Not::Empty()  {
    throw RuntimeError("");
    return nullptr;
}

std::string Not::GetName()  {
    return "not";
}

std::shared_ptr<Object> Quote::Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&)  {
    if (!Is<Cell>(obj)) {
        throw RuntimeError("");
    }
    return As<Cell>(obj)->GetFirst();
}

std::shared_ptr<Object> Quote::Empty()  {
    return nullptr;
}

std::string Quote::GetName()  {
    return "quote";
}

std::shared_ptr<Object> Equal::Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&)  {
    std::vector<std::shared_ptr<Object>> objects = GetVector(obj);

    for (size_t i = 1; i < objects.size(); ++i) {
        if (Is<Number>(objects[i - 1]) && Is<Number>(objects[i])) {
            if (As<Number>(objects[i - 1])->GetValue() != As<Number>(objects[i])->GetValue()) {
                return std::make_shared<Symbol>("#f");
            }
        } else {
            throw RuntimeError("");
        }
    }

    return std::make_shared<Symbol>("#t");
}

std::shared_ptr<Object> Equal::Empty()  {
    return std::make_shared<Symbol>("#t");
}

std::string Equal::GetName()  {
    return "=";
}

std::shared_ptr<Object> Greater::Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&)  {
    std::vector<std::shared_ptr<Object>> objects = GetVector(obj);

    for (size_t i = 1; i < objects.size(); ++i) {
        if (Is<Number>(objects[i - 1]) && Is<Number>(objects[i])) {
            if (As<Number>(objects[i - 1])->GetValue() <= As<Number>(objects[i])->GetValue()) {
                return std::make_shared<Symbol>("#f");
            }
        } else {
            throw RuntimeError("");
        }
    }

    return std::make_shared<Symbol>("#t");
}

std::shared_ptr<Object> Greater::Empty()  {
    return std::make_shared<Symbol>("#t");
}

std::string Greater::GetName()  {
    return ">";
}

std::shared_ptr<Object> GreaterEqual::Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&)  {
    std::vector<std::shared_ptr<Object>> objects = GetVector(obj);
    for (size_t i = 1; i < objects.size(); ++i) {
        if (Is<Number>(objects[i - 1]) && Is<Number>(objects[i])) {
            if (As<Number>(objects[i - 1])->GetValue() < As<Number>(objects[i])->GetValue()) {
                return std::make_shared<Symbol>("#f");
            }
        } else {
            throw RuntimeError("");
        }
    }

    return std::make_shared<Symbol>("#t");
}

std::shared_ptr<Object> GreaterEqual::Empty()  {
    return std::make_shared<Symbol>("#t");
}

std::string GreaterEqual::GetName()  {
    return ">=";
}

std::shared_ptr<Object> LessEqual::Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&)  {
    std::vector<std::shared_ptr<Object>> objects = GetVector(obj);
    for (size_t i = 1; i < objects.size(); ++i) {
        if (Is<Number>(objects[i - 1]) && Is<Number>(objects[i])) {
            if (As<Number>(objects[i - 1])->GetValue() > As<Number>(objects[i])->GetValue()) {
                return std::make_shared<Symbol>("#f");
            }
        } else {
            throw RuntimeError("");
        }
    }

    return std::make_shared<Symbol>("#t");
}

std::shared_ptr<Object> LessEqual::Empty()  {
    return std::make_shared<Symbol>("#t");
}

std::string LessEqual::GetName()  {
    return "<=";
}

std::shared_ptr<Object> Less::Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&)  {
    std::vector<std::shared_ptr<Object>> objects = GetVector(obj);
    for (size_t i = 1; i < objects.size(); ++i) {
        if (Is<Number>(objects[i - 1]) && Is<Number>(objects[i])) {
            if (As<Number>(objects[i - 1])->GetValue() >= As<Number>(objects[i])->GetValue()) {
                return std::make_shared<Symbol>("#f");
            }
        } else {
            throw RuntimeError("");
        }
    }

    return std::make_shared<Symbol>("#t");
}

std::shared_ptr<Object> Less::Empty()  {
    return std::make_shared<Symbol>("#t");
}

std::string Less::GetName()  {
    return "<";
}

std::shared_ptr<Object> Plus::Evaluate(std::shared_ptr<Object> obj, Vars& vars, Interpreter&)  {
    std::vector<std::shared_ptr<Object>> objects = GetVector(obj);
    int64_t res = 0;
    for (size_t i = 0; i < objects.size(); ++i) {
        if (Is<Number>(objects[i])) {
            res += As<Number>(objects[i])->GetValue();
        } else if (IsVar(objects[i], vars) && Is<Number>(vars[SymbolName(objects[i])])) {
            res += NumberValue(vars[SymbolName(objects[i])]);
        }
        else {
            throw RuntimeError("");
        }
    }

    return std::make_shared<Number>(res);
}

std::shared_ptr<Object> Plus::Empty()  {
    return std::make_shared<Number>(0);
}

std::string Plus::GetName()  {
    return "+";
}

std::shared_ptr<Object> Minus::Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&)  {
    std::vector<std::shared_ptr<Object>> objects = GetVector(obj);
    int64_t res;
    if (Is<Number>(objects[0])) {
        res = As<Number>(objects[0])->GetValue();
    } else {
        throw RuntimeError("");
    }
    for (size_t i = 1; i < objects.size(); ++i) {
        if (Is<Number>(objects[i])) {
            res -= As<Number>(objects[i])->GetValue();
        } else {
            throw RuntimeError("");
        }
    }

    return std::make_shared<Number>(res);
}

std::shared_ptr<Object> Minus::Empty()  {
    throw RuntimeError("");
    return nullptr;
}

std::string Minus::GetName()  {
    return "-";
}

std::shared_ptr<Object> Multiply::Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&)  {
    std::vector<std::shared_ptr<Object>> objects = GetVector(obj);
    int64_t res = 1;
    for (size_t i = 0; i < objects.size(); ++i) {
        if (Is<Number>(objects[i])) {
            res *= As<Number>(objects[i])->GetValue();
        } else {
            throw RuntimeError("");
        }
    }

    return std::make_shared<Number>(res);
}

std::shared_ptr<Object> Multiply::Empty()  {
    return std::make_shared<Number>(1);
}

std::string Multiply::GetName()  {
    return "*";
}

std::shared_ptr<Object> Divide::Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&)  {
    std::vector<std::shared_ptr<Object>> objects = GetVector(obj);

    int64_t res;
    if (Is<Number>(objects[0])) {
        res = As<Number>(objects[0])->GetValue();
    } else {
        throw RuntimeError("");
    }
    for (size_t i = 1; i < objects.size(); ++i) {
        if (Is<Number>(objects[i])) {
            res /= As<Number>(objects[i])->GetValue();
        } else {
            throw RuntimeError("");
        }
    }

    return std::make_shared<Number>(res);
}

std::shared_ptr<Object> Divide::Empty()  {
    throw RuntimeError("");
    return nullptr;
}

std::string Divide::GetName()  {
    return "/";
}

std::shared_ptr<Object> Max::Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&)  {
    std::vector<std::shared_ptr<Object>> objects = GetVector(obj);
    int64_t res;
    if (Is<Number>(objects[0])) {
        res = As<Number>(objects[0])->GetValue();
    } else {
        throw RuntimeError("");
    }
    for (size_t i = 1; i < objects.size(); ++i) {
        if (Is<Number>(objects[i])) {
            res = std::max(res, As<Number>(objects[i])->GetValue());
        } else {
            throw RuntimeError("");
        }
    }

    return std::make_shared<Number>(res);
}

std::shared_ptr<Object> Max::Empty()  {
    throw RuntimeError("");
    return nullptr;
}

std::string Max::GetName()  {
    return "max";
}

std::shared_ptr<Object> Min::Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&)  {
    std::vector<std::shared_ptr<Object>> objects = GetVector(obj);
    int64_t res;
    if (Is<Number>(objects[0])) {
        res = As<Number>(objects[0])->GetValue();
    } else {
        throw RuntimeError("");
    }
    for (size_t i = 1; i < objects.size(); ++i) {
        if (Is<Number>(objects[i])) {
            res = std::min(res, As<Number>(objects[i])->GetValue());
        } else {
            throw RuntimeError("");
        }
    }

    return std::make_shared<Number>(res);
}

std::shared_ptr<Object> Min::Empty()  {
    throw RuntimeError("");
    return nullptr;
}

std::string Min::GetName()  {
    return "min";
}

std::shared_ptr<Object> Abs::Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&)  {
    std::vector<std::shared_ptr<Object>> objects = GetVector(obj);
    if (objects.size() != 1) {
        throw RuntimeError("");
    }
    if (Is<Number>(objects[0])) {
        return std::make_shared<Number>(std::abs(As<Number>(objects[0])->GetValue()));
    } else {
        throw RuntimeError("");
    }

    return nullptr;
}

std::shared_ptr<Object> Abs::Empty()  {
    throw RuntimeError("");
    return nullptr;
}

std::string Abs::GetName()  {
    return "abs";
}

std::shared_ptr<Object> And::Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) {
    std::shared_ptr<Object> root = obj;
    std::shared_ptr<Object> cur;
    while (root) {
        cur = As<Cell>(root)->GetFirst();
        if (Is<Symbol>(cur) && As<Symbol>(cur)->GetName() == "#f") {
            return cur;
        }
        root = As<Cell>(root)->GetSecond();
    }

    return cur;
}

std::shared_ptr<Object> And::Empty()  {
    return std::make_shared<Symbol>("#t");
}

std::string And::GetName()  {
    return "and";
}

std::shared_ptr<Object> Or::Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&)  {
    std::vector<std::shared_ptr<Object>> objects = GetVector(obj);
    for (std::shared_ptr<Object> obj : objects) {
        if (!Is<Symbol>(obj) || As<Symbol>(obj)->GetName() != "#f") {
            return obj;
        }
    }

    return objects.back();
}

std::shared_ptr<Object> Or::Empty()  {
    return std::make_shared<Symbol>("#f");
}

std::string Or::GetName()  {
    return "or";
}

std::shared_ptr<Object> If::Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter& intp) {
    std::vector<std::shared_ptr<Object>> objects = GetVector(obj);
    if (objects.size() > 3) {
        throw SyntaxError("");
    }

    std::shared_ptr<Object> cond = intp.EvaluateAST(objects[0], 1);

    if (!Is<Symbol>(cond) || As<Symbol>(cond)->GetName() != "#f") {
        return intp.EvaluateAST(objects[1], 1);
    }

    if (objects.size() == 3) {
        return intp.EvaluateAST(objects[2], 1);
    }

    return nullptr;
}

std::shared_ptr<Object> If::Empty()  {
    throw SyntaxError("");
    return nullptr;
}

std::string If::GetName()  {
    return "if";
}

std::shared_ptr<Object> IsSymbol::Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) {
    std::vector<std::shared_ptr<Object>> objects = GetVector(obj);
    if (objects.size() != 1) {
        throw RuntimeError("");
    }

    if (Is<Symbol>(objects[0])) {
        return std::make_shared<Symbol>("#t");
    }
    return std::make_shared<Symbol>("#f");
}

std::shared_ptr<Object> IsSymbol::Empty()  {
    throw SyntaxError("");
    return nullptr;
}

std::string IsSymbol::GetName()  {
    return "symbol?";
}

std::shared_ptr<Object> Define::Evaluate(std::shared_ptr<Object> obj, Vars& vars, Interpreter&) {
    std::vector<std::shared_ptr<Object>> objects = GetVector(obj);
    if (objects.size() != 2) {
        throw SyntaxError("");
    }

    if (!Is<Symbol>(objects[0])) {
        throw SyntaxError("");
    }

    if (Is<Symbol>(objects[1]) && !IsBooleanSymbol(objects[1])) {
        if (!IsVar(objects[1], vars)) {
            throw NameError("");
        }

        vars[As<Symbol>(objects[0])->GetName()] = vars[As<Symbol>(objects[1])->GetName()];
        return nullptr;
    }

    vars[As<Symbol>(objects[0])->GetName()] = objects[1];

    return nullptr;
}

std::shared_ptr<Object> Define::Empty()  {
    throw SyntaxError("");
    return nullptr;
}

std::string Define::GetName()  {
    return "define";
}

std::shared_ptr<Object> Set::Evaluate(std::shared_ptr<Object> obj, Vars& vars, Interpreter&) {
    std::vector<std::shared_ptr<Object>> objects = GetVector(obj);
    if (objects.size() != 2) {
        throw SyntaxError("");
    }

    if (!Is<Symbol>(objects[0])) {
        throw SyntaxError("");
    }

    if (!IsVar(objects[0], vars)) {
        throw NameError("");
    }

    vars[As<Symbol>(objects[0])->GetName()] = objects[1];

    return nullptr;
}

std::shared_ptr<Object> Set::Empty()  {
    throw SyntaxError("");
    return nullptr;
}

std::string Set::GetName()  {
    return "set!";
}

std::shared_ptr<Object> SetCar::Evaluate(std::shared_ptr<Object> obj, Vars& vars, Interpreter&) {
    std::vector<std::shared_ptr<Object>> objects = GetVector(obj);

    if (objects.size() != 2) {
        throw SyntaxError("");
    }

    if (objects[0] && objects[1] && Is<Symbol>(objects[0]) && !IsBooleanSymbol(objects[0]) && Is<Symbol>(objects[1]) && !IsBooleanSymbol(objects[1])) {
        if (IsVar(objects[0], vars) && IsVar(objects[1], vars)) {
            As<Cell>(vars[SymbolName(objects[0])])->SetFirst(vars[SymbolName(objects[1])]);
            return nullptr;
        }
    }

    if (IsVar(objects[0], vars)) {
        As<Cell>(vars[SymbolName(objects[0])])->SetFirst(objects[1]);
        return nullptr;
    }

    As<Cell>(objects[0])->SetFirst(objects[1]);

    return nullptr;
}

std::shared_ptr<Object> SetCar::Empty()  {
    throw SyntaxError("");
    return nullptr;
}

std::string SetCar::GetName()  {
    return "set-car!";
}

std::shared_ptr<Object> SetCdr::Evaluate(std::shared_ptr<Object> obj, Vars& vars, Interpreter&) {
    std::vector<std::shared_ptr<Object>> objects = GetVector(obj);

    if (objects.size() != 2) {
        throw SyntaxError("");
    }

    if (objects[0] && objects[1] && Is<Symbol>(objects[0]) && !IsBooleanSymbol(objects[0]) && Is<Symbol>(objects[1]) && !IsBooleanSymbol(objects[1])) {
        if (IsVar(objects[0], vars) && IsVar(objects[1], vars)) {
            As<Cell>(vars[SymbolName(objects[0])])->SetSecond(vars[SymbolName(objects[1])]);
            return nullptr;
        }
    }

    if (IsVar(objects[0], vars)) {
        As<Cell>(vars[SymbolName(objects[0])])->SetSecond(objects[1]);
        return nullptr;
    }

    As<Cell>(objects[0])->SetSecond(objects[1]);

    return nullptr;
}

std::shared_ptr<Object> SetCdr::Empty()  {
    throw SyntaxError("");
    return nullptr;
}

std::string SetCdr::GetName()  {
    return "set-cdr!";
}

void FunctionProcessor::AddFunction(std::unique_ptr<Function> func) {
    funcs_[func->GetName()] = std::move(func);
}
bool FunctionProcessor::HasFunction(std::string name) {
    return funcs_.contains(name);
}
std::shared_ptr<Object> FunctionProcessor::Evaluate(const std::string& func_name, std::shared_ptr<Object> obj, Vars& vars, Interpreter& intp) {
    return funcs_[func_name]->Evaluate(obj, vars, intp);
}
std::shared_ptr<Object> FunctionProcessor::Empty(const std::string& func_name) {
    return funcs_[func_name]->Empty();
}