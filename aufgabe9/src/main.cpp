#include <iostream>
#include <ostream>
#include <ratio>
#include <sys/types.h>
// TODO define LengthInMeter, representing a float...
// support a+b, a-b, -b

struct LengthInMeter {
    float value;

    constexpr LengthInMeter operator-() {
        return LengthInMeter{ -value };
    }

    constexpr LengthInMeter operator+() {
        return LengthInMeter{ +value };
    }

    friend std::ostream& operator<<(std::ostream& str, const LengthInMeter& a) {
        return str << a.value;
    }

    operator float() {
        return value;
    }

    LengthInMeter inKm() {
        return LengthInMeter(value / 1000);
    }

    template<class T>
    constexpr float in() const {
        return value * T::den / T::num;
    }
};

constexpr LengthInMeter operator+(LengthInMeter a, LengthInMeter b) {
    return LengthInMeter{ a.value + b.value };
}

constexpr LengthInMeter operator-(LengthInMeter a, LengthInMeter b) {
    return LengthInMeter{ a.value - b.value };
}

constexpr LengthInMeter operator""_m(unsigned long long x) {
    return LengthInMeter(x);
}

constexpr LengthInMeter operator""_m(long double x) {
    return LengthInMeter(x);
}

int main() {
    LengthInMeter x1 = LengthInMeter{ 1316.5 };
    LengthInMeter x2 = -2'000'000.9_m;
    LengthInMeter x3 = 2_m;
    float x = x3; // ok
    // x1=x1+1; // does not compile
    // LengthInMeter x4 = 1316.5; // does not compile

    std::cout << "x1=" << x1 << "\n";
    std::cout << "x2=" << x2 << "\n";
    std::cout << "...=" << (x1 + x2 + x3 + 2'000'000_m).inKm() << "\n\n";

    std::cout << "meter      = " << x3 << "\n";
    std::cout << "kilometer  = " << x3.in<std::kilo>() << "\n";
    std::cout << "megameter  = " << x3.in<std::mega>() << "\n";
    std::cout << "centimeter = " << x3.in<std::centi>() << "\n";
    std::cout << "millimeter = " << x3.in<std::milli>() << "\n";
    std::cout << "nanometer  = " << x3.in<std::nano>() << "\n";
}
