#include <fft.h>

#include <fftw3.h>
#include <cstddef>
#include <memory>
#include <stdexcept>
#include <vector>
#include <cmath>

class DctCalculator::Impl {
private:
    fftw_plan plan_;
    size_t width_;
    std::vector<double> *in_;
    std::vector<double> *out_;

public:
    Impl(size_t width, std::vector<double> *input, std::vector<double> *output)
        : width_(width), in_(input), out_(output) {
        if (input->size() != width * width || output->size() != width * width) {
            throw std::invalid_argument("");
        }
    }
    void InverseImpl() {
        const double sqrt2 = std::sqrt(2.0);
        for (size_t i = 0; i < width_ * width_; ++i) {
            if (i == 0) {
                (*in_)[i] /= 2.0;
            } else if (i % width_ == 0 || i < width_) {
                (*in_)[i] /= 2 * sqrt2;
            } else {
                (*in_)[i] /= 4.0;
            }
        }
        plan_ = fftw_plan_r2r_2d(width_, width_, in_->data(), out_->data(), FFTW_REDFT01,
                                 FFTW_REDFT01, FFTW_ESTIMATE);
        fftw_execute(plan_);
        fftw_destroy_plan(plan_);
        double post_scale = 2.0 / width_;
        for (size_t i = 0; i < width_ * width_; ++i) {
            (*out_)[i] *= post_scale;
        }
    }
};

DctCalculator::DctCalculator(size_t width, std::vector<double> *input, std::vector<double> *output)
    : impl_(std::make_unique<Impl>(width, input, output)) {
}

void DctCalculator::Inverse() {
    impl_->InverseImpl();
}

DctCalculator::~DctCalculator() = default;
