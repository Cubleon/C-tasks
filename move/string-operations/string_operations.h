#pragma once

#include <cstring>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>
#include <cstddef>
#include <cctype>
#include <sstream>
#include <unistd.h>
#include <fcntl.h>

/*
`bool StartsWith(STR string, STR text)` — проверяет, что строка `string` начинается с `text`.

`bool EndsWith(STR string, STR text)` — проверяет, что строка `string` оканчивается на `text`.

`STR StripPrefix(STR string, STR prefix)` — возвращает `string` с убранным `prefix`,
если `string` не начинается на `prefix`, возвращает `string`.

`STR StripSuffix(STR string, STR suffix)` — тоже самое, но с суффиксом.

`STR ClippedSubstr(STR s, size_t pos, size_t n = STR::npos)` — тоже самое, что и `s.substr(pos, n)`,
но если `n` больше `s.size()`, то возвращается `s`.

`STR StripAsciiWhitespace(STR)` — `strip` строки, удаляем все символы с обоих концов
вида [isspace](https://en.cppreference.com/w/cpp/string/byte/isspace).

`std::vector<STR> StrSplit(STR text, STR delim)` — делаем `split` строки по `delim`. Подумайте,
прежде чем копипастить из уже имеющейся задачи. Обойдитесь одной аллокацией памяти.

`STR ReadN(STR filename, int n)` — открывает файл и читает `n` байт из filename. Используйте Linux
Syscalls `open`, `read`, `close`. Если открыть или прочитать файл нельзя, возвращает пустую строчку.

`STR AddSlash(STR path)` — добавляет к `path` файловой системы символ `/`, если его не было.

`STR RemoveSlash(STR path)` — убирает `/` из `path`, если это не сам путь `/` и путь заканчивается
на `/`.

`STR Dirname(STR path)` — известно, что `path` — корректный путь до файла без слеша на конце,
верните папку, в которой этот файл лежит без слеша на конце, если это не корень.

`STR Basename(STR path)` — известно, что `path` — корректный путь до файла, верните его название.

`STR CollapseSlashes(STR path)` — известно, что `path` — корректный путь, но `/` могут повторяться,
надо убрать все повторения.

`STR StrJoin(const std::vector<STR>& strings, STR delimiter)` — склеить все строки в одну через
`delimiter`. Обойдитесь одной аллокацией памяти.

`STR StrCat(Args...)` — склеить все аргументы в один в их строковом представлении.
Должны поддерживаться числа (`int, long, long long` и их `unsigned` версии), также все строковые
типы (`std::string, std::string_view, const char*`). Аргументов в `StrCat` не больше пяти.
Придумайте как это сделать за одну аллокацию памяти.
*/

bool StartsWith(std::string_view string, std::string_view text);

bool EndsWith(std::string_view string, std::string_view text);

std::string_view StripPrefix(const std::string_view string, std::string_view prefix);

std::string_view StripSuffix(std::string_view string, std::string_view suffix);

std::string_view ClippedSubstr(std::string_view s, size_t pos, size_t n);

std::string_view StripAsciiWhitespace(std::string_view string);

std::vector<std::string_view> StrSplit(std::string_view text, std::string_view delim);

std::string ReadN(const std::string& filename, size_t n);

std::string AddSlash(std::string_view path);

std::string_view RemoveSlash(std::string_view path);

std::string_view Dirname(std::string_view path);

std::string_view Basename(std::string_view path);

std::string CollapseSlashes(std::string_view path);

std::string StrJoin(const std::vector<std::string_view>& strings, std::string_view delimiter);

template <typename T>
size_t GetSize(T&& obj) {
    if constexpr (std::is_integral_v<T>) {
        if (obj == 0) {
            return 1;
        }
        T save = obj;
        size_t digits = 0;
        while (save != 0) {
            ++digits;
            save /= 10;
        }
        return (obj > 0) ? digits : digits + 1;
    } else if constexpr (std::is_convertible_v<T, const char*>) {
        return strlen(obj);
    } else if constexpr (true) {
        return obj.size();
    }
}

template <typename T>
void AddToString(T&& obj, std::string& to) {
    if constexpr (std::is_integral_v<T>) {
        T save = obj;
        size_t digits = 0;
        while (save != 0) {
            ++digits;
            save /= 10;
        }

        if (obj == 0) {
            digits = 1;
        }
        bool negative = (obj < 0);

        unsigned long long posit;

        if (negative) {
            posit = static_cast<unsigned long long>((obj + 1) * (-1)) + 1ull;
        } else {
            posit = static_cast<unsigned long long>(obj);
        }

        char buf[64];
        buf[0] = '0';

        size_t cur = digits - 1;
        while (posit != 0) {
            buf[cur] = ((posit % 10) + '0');
            posit /= 10;
            --cur;
        }
        if (negative) {
            to += '-';
        }
        for (size_t i = 0; i < digits; ++i) {
            to += buf[i];
        }
    } else if constexpr (std::is_convertible_v<T, const char*>) {
        to += obj;
    } else if constexpr (true) {
        to += obj;
    }
}

template <class... Args>
std::string StrCat(Args&&... args) {
    size_t total_size = 0;
    ((total_size += GetSize(std::forward<Args>(args))), ...);

    std::string s;
    s.reserve(total_size);

    ((AddToString(std::forward<Args>(args), s)), ...);

    return s;
}