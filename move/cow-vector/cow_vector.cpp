#include "cow_vector.h"
#include <vector>

State::State(const std::vector<std::string> data) : ref_count(1), data(data) {
}

COWVector::COWVector() : state_(new State({})) {
}

COWVector::~COWVector() {
    --state_->ref_count;
    if (state_->ref_count == 0) {
        delete state_;
    }
}

COWVector::COWVector(const COWVector& other) {
    state_ = other.state_;
    ++state_->ref_count;
}

COWVector& COWVector::operator=(const COWVector& other) {
    --state_->ref_count;

    state_ = other.state_;
    ++state_->ref_count;

    return *this;
}

size_t COWVector::Size() const {
    return state_->data.size();
}

void COWVector::Resize(size_t size) {
    state_->data.resize(size);
}

const std::string& COWVector::Get(size_t at) {
    return state_->data[at];
}

const std::string& COWVector::Back() {
    return state_->data.back();
}

void COWVector::PushBack(const std::string& value) {
    --state_->ref_count;
    std::vector<std::string> copy(state_->data);
    copy.emplace_back(value);
    if (state_->ref_count == 0) {
        delete state_;
    }

    state_ = new State(copy);
}
void COWVector::Set(size_t at, const std::string& value) {
    if (state_->ref_count == 1) {
        state_->data[at] = value;
    } else {
        --state_->ref_count;
        std::vector<std::string> copy(state_->data);
        copy[at] = value;
        if (state_->ref_count == 0) {
            delete state_;
        }

        state_ = new State(copy);
    }
}