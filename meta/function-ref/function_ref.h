#pragma once
#include <type_traits>
#include <utility>
#include <functional>
#include <memory>

template <class>
class FunctionRef;

template <typename R, typename... Args>
class FunctionRef<R(Args...)> {
public:
    template <typename F>
    FunctionRef(F&& f) {
        using Decayed = std::decay_t<F>;

        if constexpr (std::is_pointer_v<Decayed>) {
            func_ = reinterpret_cast<void*>(f);
            if constexpr (std::is_void_v<R>) {
                tramp_ = [](void* callback, Args... args) -> R {
                    reinterpret_cast<R (*)(Args...)>(callback)(std::forward<Args>(args)...);
                };
            } else {
                tramp_ = [](void* callback, Args... args) -> R {
                    return reinterpret_cast<R (*)(Args...)>(callback)(std::forward<Args>(args)...);
                };
            }
        } else {
            func_ = &f;
            if constexpr (std::is_void_v<R>) {
                tramp_ = [](void* callback, Args... args) -> R {
                    (*reinterpret_cast<const Decayed*>(callback))(std::forward<Args>(args)...);
                };
            } else {
                tramp_ = [](void* callback, Args... args) -> R {
                    return (*reinterpret_cast<const Decayed*>(callback))(
                        std::forward<Args>(args)...);
                };
            }
        }
    }

    R operator()(Args... args) const {
        return tramp_(func_, std::forward<Args>(args)...);
    }

private:
    void* func_ = nullptr;
    R (*tramp_)(void*, Args...) = nullptr;
};