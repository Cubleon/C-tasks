#pragma once

#include <cstddef>
#include <memory>

#include "object.h"
#include "tokenizer.h"
#include <vector>

std::shared_ptr<Object> Read(Tokenizer* tokenizer);

std::shared_ptr<Object> ReadList(Tokenizer* tokenizer);

std::shared_ptr<Object> CreateRoot(const std::vector<std::shared_ptr<Object>>& objects, size_t pos);
