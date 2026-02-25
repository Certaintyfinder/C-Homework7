#ifndef HW7_2_H
#define HW7_2_H

#include <future>
#include <thread>
#include <memory>
#include <type_traits>
#include <functional>

namespace mpcs51044 {

template<typename Func, typename ...Args>
auto my_async(Func f, Args... args) {
    using return_type = std::invoke_result_t<Func, Args...>;
    
    auto task = std::make_shared<std::packaged_task<return_type()>>(
        std::bind(std::forward<Func>(f), std::forward<Args>(args)...)
    );
    
    std::future<return_type> res = task->get_future();
    
    std::thread([task]() {
        (*task)();
    }).detach();
    
    return res;
}

}

#endif
