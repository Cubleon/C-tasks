#include <huffman.h>
#include <cstdint>
#include <memory>
#include <stdexcept>
#include <vector>
#include <optional>

class HuffmanTree::Impl {
private:
    struct Node {
        std::shared_ptr<Node> left = nullptr;
        std::shared_ptr<Node> right = nullptr;
        std::optional<uint8_t> value;

        Node(std::shared_ptr<Node> left, std::shared_ptr<Node> right) : left(left), right(right) {
        }

        Node(std::shared_ptr<Node> left, std::shared_ptr<Node> right, std::optional<uint8_t> value)
            : left(left), right(right), value(value) {
        }
    };
    std::shared_ptr<Node> root_ = nullptr;
    std::shared_ptr<Node> state_ = nullptr;

public:
    void BuildImpl(const std::vector<uint8_t> &code_lengths, const std::vector<uint8_t> &values) {
        if (code_lengths.size() > 16) {
            throw std::invalid_argument("");
        }
        size_t leaves = 0;
        for (size_t i = 0; i < code_lengths.size(); ++i) {
            if (static_cast<unsigned int>(code_lengths[i]) > (1u << (i + 1))) {
                throw std::invalid_argument("");
            }
            leaves += code_lengths[i];
        }
        if (values.size() != leaves) {
            throw std::invalid_argument("");
        }

        std::vector<uint8_t> cur_leaves = code_lengths;
        size_t cur_leaf = 0;

        root_ = BuildTree(cur_leaves, values, 0, cur_leaf);
        state_ = root_;
    }

    std::shared_ptr<Node> BuildTree(std::vector<uint8_t> &cur_leaves,
                                    const std::vector<uint8_t> &values, size_t depth,
                                    size_t &cur_leaf) {
        if (depth == cur_leaves.size()) {
            return nullptr;
        }
        if (cur_leaves[depth] == 0) {
            return std::make_shared<Node>(BuildTree(cur_leaves, values, depth + 1, cur_leaf),
                                          BuildTree(cur_leaves, values, depth + 1, cur_leaf));
        }
        if (cur_leaves[depth] == 1) {
            --cur_leaves[depth];
            ++cur_leaf;
            return std::make_shared<Node>(
                std::make_shared<Node>(nullptr, nullptr, values[cur_leaf - 1]),
                BuildTree(cur_leaves, values, depth + 1, cur_leaf));
        }

        cur_leaves[depth] -= 2;
        cur_leaf += 2;
        return std::make_shared<Node>(
            std::make_shared<Node>(nullptr, nullptr, values[cur_leaf - 2]),
            std::make_shared<Node>(nullptr, nullptr, values[cur_leaf - 1]));
    }

    bool MoveImpl(bool bit, int &value) {
        if (!state_ || !state_->left || !state_->right) {
            throw std::invalid_argument("");
        }
        state_ = !bit ? state_->left : state_->right;

        if (state_->value) {
            value = *state_->value;
            state_ = root_;
            return true;
        }

        return false;
    }
};

HuffmanTree::HuffmanTree() : impl_(std::make_unique<HuffmanTree::Impl>()){};

void HuffmanTree::Build(const std::vector<uint8_t> &code_lengths,
                        const std::vector<uint8_t> &values) {

    impl_->BuildImpl(code_lengths, values);
}

bool HuffmanTree::Move(bool bit, int &value) {
    return impl_->MoveImpl(bit, value);
}

HuffmanTree::HuffmanTree(HuffmanTree &&) = default;

HuffmanTree &HuffmanTree::operator=(HuffmanTree &&) = default;

HuffmanTree::~HuffmanTree() = default;
