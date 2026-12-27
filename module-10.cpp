#include <iostream>

class Counter {
public: 
    Counter() : count_(0) {}

    void increment() {
        count_ = count_ + 1;
    }
    void reset() {
        count_ = 0; 
    }
    int value () const {
        return count_;     
    }

private:
    int count_; 

}; 

int main() {
    Counter c; 
    c.increment();
    c.increment(); 
    std::cout << c.value() << "\n";
    return 0; 
}