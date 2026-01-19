#pragma once

#include <memory>
#include <vector>
#include "object.h"

std::vector<std::shared_ptr<Object>> GetVector(std::shared_ptr<Object> root);