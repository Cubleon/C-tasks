#pragma once

#include <memory>
#include <vector>
#include "object.h"
#include <unordered_map>

using Vars = std::unordered_map<std::string, std::shared_ptr<Object>>;

std::vector<std::shared_ptr<Object>> GetVector(std::shared_ptr<Object> root);

bool IsBooleanSymbol(std::shared_ptr<Object>);

std::string SymbolName(std::shared_ptr<Object> obj);

int64_t NumberValue(std::shared_ptr<Object> obj);

bool IsVar(std::shared_ptr<Object> obj, Vars& vars);