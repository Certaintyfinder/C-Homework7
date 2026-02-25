#ifndef HW7_3_H
#define HW7_3_H

#include <future>
#include <memory>
#include <functional>
#include <utility>
#include <type_traits>

namespace mpcs51044 {

template<typename>
class my_packaged_task;

template<typename R, typename... Args>
class my_packaged_task<R(Args...)> {
public:
    my_packaged_task() = default;

    template<typename F>
    explicit my_packaged_task(F&& f) 
        : func_(std::forward<F>(f)) {}

    my_packaged_task(my_packaged_task&& other) noexcept 
        : func_(std::move(other.func_)), 
          promise_(std::move(other.promise_)) {}

    my_packaged_task& operator=(my_packaged_task&& other) noexcept {
        func_ = std::move(other.func_);
        promise_ = std::move(other.promise_);
        return *this;
    }

    my_packaged_task(const my_packaged_task&) = delete;
    my_packaged_task& operator=(const my_packaged_task&) = delete;

    std::future<R> get_future() {
        return promise_.get_future();
    }

    void operator()(Args... args) {
        try {
            if constexpr (std::is_void_v<R>) {
                func_(std::forward<Args>(args)...);
                promise_.set_value();
            } else {
                promise_.set_value(func_(std::forward<Args>(args)...));
            }
        } catch (...) {
            promise_.set_exception(std::current_exception());
        }
    }

private:
    std::function<R(Args...)> func_;
    std::promise<R> promise_;
};

}

#endif
