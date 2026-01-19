#include "harakiri.h"

AwesomeCallback::AwesomeCallback(const std::string& s) : s_(s + "awesomeness") {
}

std::string AwesomeCallback::operator()() const&& {
    std::string copy(s_);
    delete this;
    return copy;
}