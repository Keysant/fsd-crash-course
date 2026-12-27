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

class Car {
    public: 
    Car() : number_(7), speed_(0) {}

    void set_speed(int s) {
        speed_ = s; 
    }

    void print() const {
        std::cout << "Car" << number_ << "speed: " << speed_ << "\n"; 
    }

    private: 
    int number_; 
    int speed_; 
}; 

int main() {
    Counter c; 
    c.increment();
    c.increment(); 
    std::cout << c.value() << "\n"; 

    Car my_Car; 
    my_Car.print();
    my_Car.set_speed(50);
    my_Car.print(); 

    return 0;
}