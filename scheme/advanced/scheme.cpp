#include "scheme.h"
#include <cerrno>
#include <cstdio>
#include <memory>
#include <sstream>
#include <string>
#include <variant>
#include "error.h"
#include "functions.h"
#include "helpers.h"
#include "object.h"
#include "parser.h"
#include "tokenizer.h"

Interpreter::Interpreter() {
    func_proc_ = std::make_unique<FunctionProcessor>();

    func_proc_->AddFunction(std::make_unique<IsBoolean>());
    func_proc_->AddFunction(std::make_unique<IsNumber>());
    func_proc_->AddFunction(std::make_unique<Not>());
    func_proc_->AddFunction(std::make_unique<Quote>());
    func_proc_->AddFunction(std::make_unique<And>());
    func_proc_->AddFunction(std::make_unique<Equal>());
    func_proc_->AddFunction(std::make_unique<Less>());
    func_proc_->AddFunction(std::make_unique<Greater>());
    func_proc_->AddFunction(std::make_unique<GreaterEqual>());
    func_proc_->AddFunction(std::make_unique<LessEqual>());
    func_proc_->AddFunction(std::make_unique<Or>());
    func_proc_->AddFunction(std::make_unique<Plus>());
    func_proc_->AddFunction(std::make_unique<Minus>());
    func_proc_->AddFunction(std::make_unique<Multiply>());
    func_proc_->AddFunction(std::make_unique<Divide>());
    func_proc_->AddFunction(std::make_unique<Max>());
    func_proc_->AddFunction(std::make_unique<Min>());
    func_proc_->AddFunction(std::make_unique<Abs>());
    func_proc_->AddFunction(std::make_unique<IsPair>());
    func_proc_->AddFunction(std::make_unique<IsNull>());
    func_proc_->AddFunction(std::make_unique<IsList>());
    func_proc_->AddFunction(std::make_unique<Cons>());
    func_proc_->AddFunction(std::make_unique<Car>());
    func_proc_->AddFunction(std::make_unique<Cdr>());
    func_proc_->AddFunction(std::make_unique<ToList>());
    func_proc_->AddFunction(std::make_unique<ListRef>());
    func_proc_->AddFunction(std::make_unique<ListTail>());
    func_proc_->AddFunction(std::make_unique<If>());
    func_proc_->AddFunction(std::make_unique<IsSymbol>());
    func_proc_->AddFunction(std::make_unique<Define>());
    func_proc_->AddFunction(std::make_unique<Set>());
    func_proc_->AddFunction(std::make_unique<SetCar>());
    func_proc_->AddFunction(std::make_unique<SetCdr>());
}

std::string Interpreter::Run(const std::string& expr) {
    std::stringstream ss(expr);
    Tokenizer tokenizer(&ss);
    std::shared_ptr<Object> root = Read(&tokenizer);

    
    if (!tokenizer.IsEnd()) {
        throw SyntaxError("");
    }

    std::shared_ptr<Object> result = EvaluateAST(root, 0);

    return SerializeAST(result, true);

    throw RuntimeError("");

    return "";
}

std::shared_ptr<Object> Interpreter::EvaluateAST(std::shared_ptr<Object> obj, int state) {
    if (!obj) {
        return nullptr;
    }

    if (state == 0 && Is<Symbol>(obj) && !IsBooleanSymbol(obj)) {
        if (!IsVar(obj, vars_)) {
            throw NameError("");
        }
        return vars_[SymbolName(obj)];
    }


    if (!Is<Cell>(obj)) {
        return obj;
    }

    std::shared_ptr<Object> first = As<Cell>(obj)->GetFirst();
    std::shared_ptr<Object> second = As<Cell>(obj)->GetSecond();

    if (Is<Symbol>(first) && func_proc_->HasFunction(As<Symbol>(first)->GetName())) {
        if (!second) {
            return func_proc_->Empty(As<Symbol>(first)->GetName());
        }
        if (As<Symbol>(first)->GetName() == "quote") {
            return func_proc_->Evaluate(As<Symbol>(first)->GetName(), second, vars_, *this);
        }

        if (As<Symbol>(first)->GetName() == "if") {
            return func_proc_->Evaluate(As<Symbol>(first)->GetName(), second, vars_, *this);
        }

        return func_proc_->Evaluate(As<Symbol>(first)->GetName(), EvaluateAST(second, 1), vars_, *this);
        
    }

    if (state == 0) {
        throw RuntimeError("");
    }

    first = EvaluateAST(first, state);
    second = EvaluateAST(second, state);

    return std::make_shared<Cell>(first, second);
}

std::string Interpreter::SerializeAST(std::shared_ptr<Object> obj, bool root) {
    if (!obj) {
        return "()";
    }

    if (Is<Number>(obj)) {
        return std::to_string(As<Number>(obj)->GetValue());
    }
    if (Is<Symbol>(obj)) {
        return As<Symbol>(obj)->GetName();
    }

    std::shared_ptr<Object> first = As<Cell>(obj)->GetFirst();
    std::shared_ptr<Object> second = As<Cell>(obj)->GetSecond();

    if (!second) {
        if (root) {
            return '(' + SerializeAST(first, false) + ')';
        }
        return SerializeAST(first, false);
    }

    if (Is<Cell>(second)) {
        if (root) {
            return '(' + SerializeAST(first, false) + ' ' + SerializeAST(second, false) + ')';
        }
        return SerializeAST(first, false) + ' ' + SerializeAST(second, false);
    }

    if (root) {
        return '(' + SerializeAST(first, false) + " . " + SerializeAST(second, false) + ')';
    }

    return SerializeAST(first, false) + " . " + SerializeAST(second, false);
}