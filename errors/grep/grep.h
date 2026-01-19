#pragma once

#include <cstddef>
#include <optional>
#include <fstream>
#include <iostream>
#include <functional>
#include <algorithm>

#include <filesystem>
#include "utf8/checked.h"

#include <utf8.h>

using std::optional;
namespace fs = std::filesystem;

struct GrepOptions {
    optional<size_t> look_ahead_length;
    size_t max_matches_per_line;

    GrepOptions() {
        max_matches_per_line = 10;
    }

    GrepOptions(size_t look_ahead_length) : GrepOptions() {
        this->look_ahead_length = look_ahead_length;
    }

    GrepOptions(optional<size_t> look_ahead_length, size_t max_matches_per_line) {
        this->look_ahead_length = look_ahead_length;
        this->max_matches_per_line = max_matches_per_line;
    }
};

template<typename Visitor>
void Process(const fs::directory_entry dir_entry, const std::string& pattern, Visitor visitor, const GrepOptions& options) {
    if (dir_entry.is_regular_file()) {
        std::ifstream inp(dir_entry.path());
        std::string line;
        size_t line_cnt = 1;

        while (getline(inp, line)) {
            auto begin_line = utf8::iterator<std::string::iterator>(line.begin(), line.begin(), line.end());
            auto end_line = utf8::iterator<std::string::iterator>(line.end(), line.begin(), line.end());

            auto begin_pattern = utf8::iterator<std::string::const_iterator>(pattern.begin(), pattern.begin(), pattern.end());
            auto end_pattern = utf8::iterator<std::string::const_iterator>(pattern.end(), pattern.begin(), pattern.end());


            auto start = std::search(begin_line, end_line,
                                    std::default_searcher(begin_pattern, end_pattern));
            size_t matches = 0;
            while (start != end_line && matches < options.max_matches_per_line) {
                optional<std::string> after_match;
                auto start_save = start;
                if (options.look_ahead_length.has_value()) {
                    after_match = "";
                    auto cur = start.base() + pattern.size();
                    for (size_t i = 0; i < static_cast<size_t>(utf8::distance(pattern.begin(), pattern.end())); ++i) {
                        ++start;
                    } 
                    size_t cnt = 0;
                    while (cur != line.end() && cnt < options.look_ahead_length) {
                        ++start;
                        ++cnt;
                        while (cur != start.base() && cur != line.end()) {
                            after_match.value() += *cur;
                            ++cur;
                        }
                    }
                }
                
                start = start_save;
                visitor.OnMatch(dir_entry.path(), line_cnt, std::distance(begin_line, start) + 1,
                                after_match);
                start = std::search(++start, end_line,
                                    std::default_searcher(begin_pattern, end_pattern));
                ++matches;
            }
            ++line_cnt;
        }
    }
}

template <class Visitor>
void Grep(const std::string& path, const std::string& pattern, Visitor visitor,
          const GrepOptions& options) {
    fs::directory_entry tmp = fs::directory_entry(path);
    if (tmp.is_directory()) {
        for (const fs::directory_entry& dir_entry : fs::recursive_directory_iterator(path)) {
            try {
                Process(dir_entry, pattern, visitor, options);
            } catch(...) {
            }
            
        }
    } else {
        try {
            Process(tmp, pattern, visitor, options);
        } catch(...) {
        }
        
    }
    
}
