#include "string_operations.h"
#include <sys/fcntl.h>

bool StartsWith(std::string_view string, std::string_view text) {
    if (text.size() > string.size()) {
        return false;
    }

    for (size_t i = 0; i < text.size(); ++i) {
        if (text[i] != string[i]) {
            return false;
        }
    }

    return true;
}

bool EndsWith(std::string_view string, std::string_view text) {
    if (text.size() > string.size()) {
        return false;
    }

    size_t off = string.size() - text.size();

    for (size_t i = 0; i < text.size(); ++i) {
        if (text[i] != string[i + off]) {
            return false;
        }
    }

    return true;
}

std::string_view StripPrefix(std::string_view string, std::string_view prefix) {
    if (!StartsWith(string, prefix)) {
        return string;
    }

    string.remove_prefix(prefix.size());

    return string;
}

std::string_view StripSuffix(std::string_view string, std::string_view suffix) {
    if (!EndsWith(string, suffix)) {
        return string;
    }

    string.remove_suffix(suffix.size());

    return string;
}

std::string_view ClippedSubstr(std::string_view s, size_t pos, size_t n) {
    if (n > s.size()) {
        return s;
    }

    return s.substr(pos, n);
}

std::string_view StripAsciiWhitespace(std::string_view string) {
    size_t pos_pref = 0;
    while (pos_pref < string.size() && std::isspace(string[pos_pref])) {
        ++pos_pref;
    }
    size_t pos_suff = string.size() - 1;
    while (pos_suff > 0 && std::isspace(string[pos_suff])) {
        --pos_suff;
    }

    if (pos_pref <= pos_suff) {
        return string.substr(pos_pref, pos_suff - pos_pref + 1);
    }

    return "";
}

std::vector<std::string_view> StrSplit(std::string_view text, std::string_view delim) {
    size_t pos_search = 0;
    size_t pos_found = text.find(delim, pos_search);
    size_t entries = 0;
    while (pos_found != std::string_view::npos) {
        pos_search = pos_found + delim.size();
        pos_found = text.find(delim, pos_search);
        ++entries;
    }

    std::vector<std::string_view> splitted;
    splitted.reserve(entries + 1);

    pos_search = 0;
    pos_found = text.find(delim, pos_search);
    while (pos_found != std::string_view::npos) {
        splitted.emplace_back(text.substr(pos_search, pos_found - pos_search));
        pos_search = pos_found + delim.size();
        pos_found = text.find(delim, pos_search);
    }

    splitted.emplace_back(text.substr(pos_search));

    return splitted;
}

std::string ReadN(const std::string& filename, size_t n) {
    int fd = open(filename.data(), O_RDONLY);
    if (fd == -1) {
        return "";
    }
    std::string buff(n, 0);
    size_t cur = 0;
    while (cur < n) {
        ssize_t r = read(fd, buff.data() + cur, n - cur);
        if (r == -1) {
            close(fd);
            return "";
        }
        cur += r;
    }
    close(fd);

    return buff;
}

std::string AddSlash(std::string_view path) {
    if (path.back() == '/') {
        return std::string(path);
    }

    std::string copy;
    copy.reserve(path.size() + 1);

    copy += path;
    copy += '/';

    return copy;
}

std::string_view RemoveSlash(std::string_view path) {
    if (path.back() == '/' && path.size() > 1) {
        return path.substr(0, path.size() - 1);
        ;
    }

    return path;
}

std::string_view Dirname(std::string_view path) {
    size_t last_slash = path.rfind('/');
    if (last_slash == 0) {
        return path.substr(0, 1);
    }
    return path.substr(0, last_slash);
}

std::string_view Basename(std::string_view path) {
    size_t last_slash = path.rfind('/');
    return path.substr(last_slash + 1);
}

std::string CollapseSlashes(std::string_view path) {
    if (path.empty()) {
        return std::string(path);
    }
    size_t pos = 0;
    size_t end_slash = 0;
    std::string res;
    res.reserve(path.size());
    bool start = false;
    while (pos < path.size()) {
        if (path[pos] == '/' && !start) {
            res += path.substr(end_slash, pos - end_slash + 1);
            start = true;
        } else if (path[pos] != '/' && start) {
            end_slash = pos;
            start = false;
        }
        ++pos;
    }

    if (path.back() != '/') {
        res += path.substr(end_slash, pos - end_slash + 1);
    }

    return res;
}

std::string StrJoin(const std::vector<std::string_view>& strings, std::string_view delimiter) {
    if (strings.empty()) {
        return "";
    }
    std::string s;
    size_t total_size = 0;
    for (size_t i = 0; i < strings.size(); ++i) {
        total_size += strings[i].size();
    }
    s.reserve(total_size + delimiter.size() * (strings.size() - 1));

    for (size_t i = 0; i < strings.size() - 1; ++i) {
        s += strings[i];
        s += delimiter;
    }
    s += strings.back();

    return s;
}
