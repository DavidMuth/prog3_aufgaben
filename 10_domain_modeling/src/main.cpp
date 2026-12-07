#include <iostream>
#include <memory>
#include <typeinfo>

struct Base {
    virtual ~Base() = default;
};

template<class T>
struct Data : Base {
    T x;
    Data(T x) : x(x) {};
};

struct Any {
    std::unique_ptr<Base> ptr;

    template<class T>
    void set(T x) { // store x
        ptr = std::make_unique<Data<T>>(x);
    }

    template<class T>
    T get() { // return T or
        // TODO  // raise bad_cast
        return dynamic_cast<Data<T>&>(*ptr).x;
    }
};

int main() {
    Any a;
    a.set(8.0);
    std::cout << a.get<double>() << "\n";
    // error:
    try {
        std::cout << a.get<int>() << "\n";
    } catch (std::bad_cast b) {
        std::cout << "Caught: " << b.what();
    }
}
