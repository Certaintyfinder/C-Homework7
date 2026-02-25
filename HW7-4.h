#ifndef HW7_4_H
#define HW7_4_H

#include <condition_variable>
#include <mutex>
#include <memory>
#include <exception>
#include <type_traits>

namespace mpcs51044 {

template <typename T>
struct SharedState {
    T value;
    std::exception_ptr exc;
    bool ready = false;
    std::mutex mtx;
    std::condition_variable cv;
};

template <>
struct SharedState<void> {
    std::exception_ptr exc;
    bool ready = false;
    std::mutex mtx;
    std::condition_variable cv;
};

template <typename T>
class my_future {
public:
    my_future(std::shared_ptr<SharedState<T>> state) : state_(state) {}
    T get() {
        std::unique_lock<std::mutex> lock(state_->mtx);
        state_->cv.wait(lock, [this] { return state_->ready; });
        if (state_->exc) std::rethrow_exception(state_->exc);
        if constexpr (!std::is_void_v<T>) return state_->value;
    }
private:
    std::shared_ptr<SharedState<T>> state_;
};

template <typename T>
class my_promise {
public:
    my_promise() : state_(std::make_shared<SharedState<T>>()) {}
    my_future<T> get_future() { return my_future<T>(state_); }
    void set_value(T val) {
        {
            std::lock_guard<std::mutex> lock(state_->mtx);
            state_->value = std::move(val);
            state_->ready = true;
        }
        state_->cv.notify_all();
    }
    void set_exception(std::exception_ptr p) {
        {
            std::lock_guard<std::mutex> lock(state_->mtx);
            state_->exc = p;
            state_->ready = true;
        }
        state_->cv.notify_all();
    }
private:
    std::shared_ptr<SharedState<T>> state_;
};

template <>
class my_promise<void> {
public:
    my_promise() : state_(std::make_shared<SharedState<void>>()) {}
    my_future<void> get_future() { return my_future<void>(state_); }
    void set_value() {
        {
            std::lock_guard<std::mutex> lock(state_->mtx);
            state_->ready = true;
        }
        state_->cv.notify_all();
    }
    void set_exception(std::exception_ptr p) {
        {
            std::lock_guard<std::mutex> lock(state_->mtx);
            state_->exc = p;
            state_->ready = true;
        }
        state_->cv.notify_all();
    }
private:
    std::shared_ptr<SharedState<void>> state_;
};

}

#endif
