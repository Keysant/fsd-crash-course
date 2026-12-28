#include "counter.h"

class Counter {
public:
    Counter() : count_(0) {}
    void increment() { count_ = count_ + 1; }
    int value() const { return count_; }
private:
    int count_;
};

static Counter g_counter;    // the one real counter

void *counter_create(void) {
    return &g_counter;
}

void counter_inc(void *h) {
    static_cast<Counter*>(h)->increment();
}

int counter_value(void *h) {
    return static_cast<Counter*>(h)->value();
}