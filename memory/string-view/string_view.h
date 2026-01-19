#pragma once

#include <cstring>
#include <string>

class StringView {
private:
    const char* view_;
    size_t sz_;

public:
    StringView(const std::string& s, size_t begin, size_t len)
        : view_(s.c_str() + begin), sz_(std::min(len, s.size() - begin)) {
    }

    StringView(const std::string& s) : StringView(s, 0, s.size()) {
    }

    StringView(const std::string& s, size_t begin) : StringView(s, begin, s.size() - begin) {
    }

    StringView(const char* s) : view_(s), sz_(std::strlen(s)) {
    }

    StringView(const char* s, size_t len) : view_(s), sz_(len) {
    }

    int operator[](size_t i) const {
        return view_[i];
    }

    size_t Size() const {
        return sz_;
    }
};
