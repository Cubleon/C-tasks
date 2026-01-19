#pragma once

#include <memory>
#include <string>
#include <unordered_map>
#include "object.h"
#include "functions.h"

struct FunctionProcessor;

class Interpreter {
public:
    Interpreter();
    std::string Run(const std::string&);
    std::shared_ptr<Object> EvaluateAST(std::shared_ptr<Object>, int state);
    std::string SerializeAST(std::shared_ptr<Object>, bool root);

private:
    std::unique_ptr<FunctionProcessor> func_proc_;
    Vars vars_;
};