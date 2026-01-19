#include "helpers.h"
#include "object.h"

std::vector<std::shared_ptr<Object>> GetVector(std::shared_ptr<Object> root) {
    std::vector<std::shared_ptr<Object>> v;
    if (!Is<Cell>(root)) {
        return {root};
    }
    while (root) {
        if (!Is<Cell>(root)) {
            v.push_back(root);
            break;
        }
        v.push_back(As<Cell>(root)->GetFirst());
        root = As<Cell>(root)->GetSecond();
    }

    return v;
}