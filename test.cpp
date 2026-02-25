#include "HW7-1.h"
#include "HW7-2.h"
#include "HW7-3.h"
#include "HW7-4.h"
#include <iostream>
#include <cassert>
#include <thread>
#include <string>

int main() {
    // HW7-1
    mpcs51044::Stack s;
    s.push(1);
    s.push(2);
    assert(s.pop() == 2);
    assert(s.pop() == 1);
    assert(s.pop() == 0);

    // HW7-2
    auto f2 = mpcs51044::my_async([](int a, int b) { return a + b; }, 10, 20);
    assert(f2.get() == 30);

    // HW7-3
    mpcs51044::my_packaged_task<int(int)> task([](int x) { return x * 2; });
    auto f3 = task.get_future();
    task(21);
    assert(f3.get() == 42);

    // HW7-4
    mpcs51044::my_promise<std::string> p;
    auto f4 = p.get_future();
    std::thread t([&p]() { p.set_value("success"); });
    assert(f4.get() == "success");
    t.join();

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
