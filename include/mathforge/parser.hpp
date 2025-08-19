
#pragma once
#include "expr.hpp"
#include <string>

namespace mf {
// Parse infix expression with +,-,*,/,^ and parentheses and symbols/numbers
E parse(const std::string& src);
} // namespace mf
