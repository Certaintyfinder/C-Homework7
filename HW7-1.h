#ifndef LOCK_FREE_STACK_H
#  define LOCK_FREE_STACK_H
#include<atomic>
#include<memory>
#include <cstdint>
using std::atomic;

namespace mpcs51044 {
struct StackItem {
  StackItem(int val) : next(0), value(val) {}
  StackItem *next;
  int value;
};

struct StackHead {
  StackItem *link;
  uintptr_t count;
};

struct Stack {
  Stack();
  int pop();
  void push(int);
private:
  atomic<StackHead> head;
};

inline Stack::Stack()
{
  StackHead init;
  init.link = nullptr;
  init.count = 0;
  head.store(init);
}

inline int
Stack::pop()
{
    StackHead expected = head.load();
    StackHead newHead;
    bool succeeded = false;
    while(!succeeded) {
        if(expected.link == 0) {
            return 0;
        }
        newHead.link = expected.link->next;
        newHead.count = expected.count + 1;
        succeeded = head.compare_exchange_weak(expected, newHead);
    }
    int value = expected.link->value;
    delete expected.link;
    return value;
}

inline void
Stack::push(int val)
{
    StackItem *newItem = new StackItem(val);
    StackHead expected = head.load();
    StackHead newHead;
    bool succeeded = false;
    while(!succeeded) {
        newItem->next = expected.link;
        newHead.link = newItem;
        newHead.count = expected.count + 1;
        succeeded = head.compare_exchange_weak(expected, newHead);
    }
}
}
#endif
