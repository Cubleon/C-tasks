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

struct Function {
    virtual std::shared_ptr<Object> Evaluate(std::shared_ptr<Object>) {
        return nullptr;
    }
    virtual std::shared_ptr<Object> Empty() {
        return nullptr;
    }
    virtual std::string GetName() {
        return "";
    }
    virtual ~Function() = default;
};

struct IsBoolean : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj) override {
        std::vector<std::shared_ptr<Object>> objects = GetVector(obj);
        if (objects.size() != 1) {
            throw RuntimeError("");
        }
        if (Is<Symbol>(objects[0]) && (As<Symbol>(objects[0])->GetName() == "#f" ||
                                       As<Symbol>(objects[0])->GetName() == "#t")) {
            return std::make_shared<Symbol>("#t");
        } else {
            return std::make_shared<Symbol>("#f");
        }
    }
    std::shared_ptr<Object> Empty() override {
        throw RuntimeError("");
        return nullptr;
    }
    std::string GetName() override {
        return "boolean?";
    }
};

struct IsNumber : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj) override {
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
    std::shared_ptr<Object> Empty() override {
        throw RuntimeError("");
        return nullptr;
    }

    std::string GetName() override {
        return "number?";
    }
};

struct IsPair : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj) override {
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

    std::shared_ptr<Object> Empty() override {
        throw RuntimeError("");
        return nullptr;
    }

    std::string GetName() override {
        return "pair?";
    }
};

struct IsNull : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj) override {
        std::vector<std::shared_ptr<Object>> objects = GetVector(obj);
        if (objects.size() != 1) {
            throw RuntimeError("");
        }
        if (objects[0]) {
            return std::make_shared<Symbol>("#f");
        }
        return std::make_shared<Symbol>("#t");
    }

    std::shared_ptr<Object> Empty() override {
        throw RuntimeError("");
        return nullptr;
    }

    std::string GetName() override {
        return "null?";
    }
};

struct IsList : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj) override {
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

    std::shared_ptr<Object> Empty() override {
        throw RuntimeError("");
        return nullptr;
    }

    std::string GetName() override {
        return "list?";
    }
};

struct ToList : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj) override {
        return obj;
    }

    std::shared_ptr<Object> Empty() override {
        return nullptr;
    }

    std::string GetName() override {
        return "list";
    }
};

struct ListRef : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj) override {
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

    std::shared_ptr<Object> Empty() override {
        throw RuntimeError("");
        return nullptr;
    }

    std::string GetName() override {
        return "list-ref";
    }
};

struct ListTail : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj) override {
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

    std::shared_ptr<Object> Empty() override {
        throw RuntimeError("");
        return nullptr;
    }

    std::string GetName() override {
        return "list-tail";
    }
};

struct Cons : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj) override {
        std::vector<std::shared_ptr<Object>> objects = GetVector(obj);
        if (objects.size() != 2) {
            throw RuntimeError("");
        }

        return std::make_shared<Cell>(objects[0], objects[1]);
    }

    std::shared_ptr<Object> Empty() override {
        throw RuntimeError("");
        return nullptr;
    }

    std::string GetName() override {
        return "cons";
    }
};

struct Car : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj) override {
        std::vector<std::shared_ptr<Object>> objects = GetVector(obj);
        if (objects.size() != 1) {
            throw RuntimeError("");
        }

        if (!Is<Cell>(objects[0])) {
            throw RuntimeError("");
        }

        return As<Cell>(objects[0])->GetFirst();
    }

    std::shared_ptr<Object> Empty() override {
        throw RuntimeError("");
        return nullptr;
    }

    std::string GetName() override {
        return "car";
    }
};

struct Cdr : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj) override {
        std::vector<std::shared_ptr<Object>> objects = GetVector(obj);
        if (objects.size() != 1) {
            throw RuntimeError("");
        }

        if (!Is<Cell>(objects[0])) {
            throw RuntimeError("");
        }

        return As<Cell>(objects[0])->GetSecond();
    }

    std::shared_ptr<Object> Empty() override {
        throw RuntimeError("");
        return nullptr;
    }

    std::string GetName() override {
        return "cdr";
    }
};

struct Not : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj) override {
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

    std::shared_ptr<Object> Empty() override {
        throw RuntimeError("");
        return nullptr;
    }

    std::string GetName() override {
        return "not";
    }
};

struct Quote : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj) override {
        if (!Is<Cell>(obj)) {
            throw RuntimeError("");
        }
        return As<Cell>(obj)->GetFirst();
    }

    std::shared_ptr<Object> Empty() override {
        return nullptr;
    }

    std::string GetName() override {
        return "quote";
    }
};

struct Equal : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj) override {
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

    std::shared_ptr<Object> Empty() override {
        return std::make_shared<Symbol>("#t");
    }

    std::string GetName() override {
        return "=";
    }
};

struct Greater : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj) override {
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

    std::shared_ptr<Object> Empty() override {
        return std::make_shared<Symbol>("#t");
    }

    std::string GetName() override {
        return ">";
    }
};

struct GreaterEqual : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj) override {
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

    std::shared_ptr<Object> Empty() override {
        return std::make_shared<Symbol>("#t");
    }

    std::string GetName() override {
        return ">=";
    }
};

struct LessEqual : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj) override {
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

    std::shared_ptr<Object> Empty() override {
        return std::make_shared<Symbol>("#t");
    }

    std::string GetName() override {
        return "<=";
    }
};

struct Less : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj) override {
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

    std::shared_ptr<Object> Empty() override {
        return std::make_shared<Symbol>("#t");
    }

    std::string GetName() override {
        return "<";
    }
};

struct Plus : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj) override {
        std::vector<std::shared_ptr<Object>> objects = GetVector(obj);
        int64_t res = 0;
        for (size_t i = 0; i < objects.size(); ++i) {
            if (Is<Number>(objects[i])) {
                res += As<Number>(objects[i])->GetValue();
            } else {
                throw RuntimeError("");
            }
        }

        return std::make_shared<Number>(res);
    }

    std::shared_ptr<Object> Empty() override {
        return std::make_shared<Number>(0);
    }

    std::string GetName() override {
        return "+";
    }
};

struct Minus : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj) override {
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

    std::shared_ptr<Object> Empty() override {
        throw RuntimeError("");
        return nullptr;
    }

    std::string GetName() override {
        return "-";
    }
};

struct Multiply : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj) override {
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

    std::shared_ptr<Object> Empty() override {
        return std::make_shared<Number>(1);
    }

    std::string GetName() override {
        return "*";
    }
};

struct Divide : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj) override {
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

    std::shared_ptr<Object> Empty() override {
        throw RuntimeError("");
        return nullptr;
    }

    std::string GetName() override {
        return "/";
    }
};

struct Max : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj) override {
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

    std::shared_ptr<Object> Empty() override {
        throw RuntimeError("");
        return nullptr;
    }

    std::string GetName() override {
        return "max";
    }
};

struct Min : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj) override {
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

    std::shared_ptr<Object> Empty() override {
        throw RuntimeError("");
        return nullptr;
    }

    std::string GetName() override {
        return "min";
    }
};

struct Abs : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj) override {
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

    std::shared_ptr<Object> Empty() override {
        throw RuntimeError("");
        return nullptr;
    }

    std::string GetName() override {
        return "abs";
    }
};

struct And : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj) override {
        std::vector<std::shared_ptr<Object>> objects = GetVector(obj);
        for (std::shared_ptr<Object> obj : objects) {
            if (Is<Symbol>(obj) && As<Symbol>(obj)->GetName() == "#f") {
                return obj;
            }
        }

        return objects.back();
    }

    std::shared_ptr<Object> Empty() override {
        return std::make_shared<Symbol>("#t");
    }

    std::string GetName() override {
        return "and";
    }
};

struct Or : Function {
    std::shared_ptr<Object> Evaluate(std::shared_ptr<Object> obj) override {
        std::vector<std::shared_ptr<Object>> objects = GetVector(obj);
        for (std::shared_ptr<Object> obj : objects) {
            if (!Is<Symbol>(obj) || As<Symbol>(obj)->GetName() != "#f") {
                return obj;
            }
        }

        return objects.back();
    }

    std::shared_ptr<Object> Empty() override {
        return std::make_shared<Symbol>("#f");
    }

    std::string GetName() override {
        return "or";
    }
};

struct FunctionProcessor {
public:
    void AddFunction(std::unique_ptr<Function> func) {
        funcs_[func->GetName()] = std::move(func);
    }
    bool HasFunction(std::string name) {
        return funcs_.contains(name);
    }
    std::shared_ptr<Object> Evaluate(const std::string& func_name, std::shared_ptr<Object> obj) {
        return funcs_[func_name]->Evaluate(obj);
    }
    std::shared_ptr<Object> Empty(const std::string& func_name) {
        return funcs_[func_name]->Empty();
    }

private:
    std::unordered_map<std::string, std::unique_ptr<Function>> funcs_;
};