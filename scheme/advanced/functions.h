#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <memory>
#include <unordered_map>
#include <vector>
#include "error.h"
#include "object.h"
#include "helpers.h"

#include <iostream>

#include "scheme.h"

class Interpreter;

using Vars = std::unordered_map<std::string, std::shared_ptr<Object>>;

struct Function {
    virtual std::shared_ptr<Object> Evaluate(std::shared_ptr<Object>, Vars&, Interpreter&) = 0;
    virtual std::shared_ptr<Object> Empty() = 0;
    virtual std::string GetName() = 0;
    virtual ~Function() = default;
};

struct IsBoolean : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) override;
    std::shared_ptr<Object> Empty() override;
    std::string GetName() override;
};

struct IsNumber : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) override;
    std::shared_ptr<Object> Empty() override;
    std::string GetName() override;
};

struct IsPair : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) override;
    std::shared_ptr<Object> Empty() override;
    std::string GetName() override;
};

struct IsNull : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) override;
    std::shared_ptr<Object> Empty() override;
    std::string GetName() override;
};

struct IsList : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) override;
    std::shared_ptr<Object> Empty() override;
    std::string GetName() override;
};

struct ToList : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) override;
    std::shared_ptr<Object> Empty() override;
    std::string GetName() override;
};

struct ListRef : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) override;
    std::shared_ptr<Object> Empty() override;
    std::string GetName() override;
};

struct ListTail : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) override;
    std::shared_ptr<Object> Empty() override;
    std::string GetName() override;
};

struct Cons : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) override;
    std::shared_ptr<Object> Empty() override;
    std::string GetName() override;
};

struct Car : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) override;
    std::shared_ptr<Object> Empty() override;
    std::string GetName() override;
};

struct Cdr : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) override;
    std::shared_ptr<Object> Empty() override;
    std::string GetName() override;
};

struct Not : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) override;
    std::shared_ptr<Object> Empty() override;
    std::string GetName() override;
};

struct Quote : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) override;
    std::shared_ptr<Object> Empty() override;
    std::string GetName() override;
};

struct Equal : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) override;
    std::shared_ptr<Object> Empty() override;
    std::string GetName() override;
};

struct Greater : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) override;
    std::shared_ptr<Object> Empty() override;
    std::string GetName() override;
};

struct GreaterEqual : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) override;
    std::shared_ptr<Object> Empty() override;
    std::string GetName() override;
};

struct LessEqual : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) override;
    std::shared_ptr<Object> Empty() override;
    std::string GetName() override;
};

struct Less : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) override;
    std::shared_ptr<Object> Empty() override;
    std::string GetName() override;
};

struct Plus : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) override;
    std::shared_ptr<Object> Empty() override;
    std::string GetName() override;
};

struct Minus : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) override;
    std::shared_ptr<Object> Empty() override;
    std::string GetName() override;
};

struct Multiply : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) override;
    std::shared_ptr<Object> Empty() override;
    std::string GetName() override;
};

struct Divide : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) override;
    std::shared_ptr<Object> Empty() override;
    std::string GetName() override;
};

struct Max : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) override;
    std::shared_ptr<Object> Empty() override;
    std::string GetName() override;
};

struct Min : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) override;
    std::shared_ptr<Object> Empty() override;
    std::string GetName() override;
};

struct Abs : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) override;
    std::shared_ptr<Object> Empty() override;
    std::string GetName() override;
};

struct And : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) override;
    std::shared_ptr<Object> Empty() override;
    std::string GetName() override;
};

struct Or : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) override;
    std::shared_ptr<Object> Empty() override;
    std::string GetName() override;
};


struct If : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) override;
    std::shared_ptr<Object> Empty() override;
    std::string GetName() override;
};

struct IsSymbol : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) override;
    std::shared_ptr<Object> Empty() override;
    std::string GetName() override;
};

struct Define : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) override;
    std::shared_ptr<Object> Empty() override;
    std::string GetName() override;
};

struct Set : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) override;
    std::shared_ptr<Object> Empty() override;
    std::string GetName() override;
};

struct SetCar : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) override;
    std::shared_ptr<Object> Empty() override;
    std::string GetName() override;
};

struct SetCdr : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj, Vars&, Interpreter&) override;
    std::shared_ptr<Object> Empty() override;
    std::string GetName() override;
};

struct FunctionProcessor {
public:
    void AddFunction(std::unique_ptr<Function> func);
    bool HasFunction(std::string name);
    std::shared_ptr<Object> Evaluate(const std::string& func_name, std::shared_ptr<Object> obj, Vars&, Interpreter&);
    std::shared_ptr<Object> Empty(const std::string& func_name);

private:
    std::unordered_map<std::string, std::unique_ptr<Function>> funcs_;
};