
#include <concepts>
#include <cstdint>
#include <iostream>
#include <ratio>
#include <type_traits>

template<typename T>
concept Ratio = requires() {
    { auto{ T::num } } -> std::integral;
    { auto{ T::den } } -> std::integral;
};

template<Ratio A, Ratio B>
using MaxRatioT = std::conditional_t<std::ratio_greater_equal_v<A, B>, A, B>;

template<Ratio A, Ratio B>
using MinRatioT = std::conditional_t<std::ratio_less_v<A, B>, A, B>;

// TODO define LengthInMeter, representing a float...
// support a+b, a-b, -b
template<Ratio R = std::ratio<1>>
class Length {
public:
    constexpr explicit Length(double v) : value{ v } {}

    template<Ratio O>
    friend constexpr auto operator+(const Length<R>& a, const Length<O>& b) -> Length<MaxRatioT<R, O>> {
        const double ac = a.template in<MaxRatioT<R, O>>();
        const double bc = b.template in<MaxRatioT<R, O>>();
        return Length<MaxRatioT<R, O>>{ ac + bc };
    }

    template<Ratio O>
    friend constexpr auto operator-(const Length<R>& a, const Length<O>& b) -> Length<MaxRatioT<R, O>> {
        const double ac = a.template in<MaxRatioT<R, O>>();
        const double bc = b.template in<MaxRatioT<R, O>>();
        return Length<MaxRatioT<R, O>>{ ac - bc };
    }

    friend constexpr Length operator-(const Length& a) {
        return Length{ -a.value };
    }

    template<std::floating_point T>
    constexpr operator T() const;

    friend constexpr std::ostream& operator<<(std::ostream& str, const Length& len) {
        str << len.value;
        return str;
    }

    template<Ratio O>
    constexpr Length<O> in() const;

    constexpr Length<std::kilo> inKm() const {
        return in<std::kilo>();
    }

private:
    double value;
};

constexpr Length<> operator""_m(long double v) {
    return Length{ static_cast<double>(v) };
}

constexpr Length<> operator""_m(unsigned long long v) {
    return Length{ static_cast<double>(v) };
}

template<Ratio R>
template<std::floating_point T>
constexpr Length<R>::operator T() const {
    return static_cast<T>(value);
}

/*
template<Ratio R>
constexpr std::ostream& operator<<(std::ostream& str, const Length<R>& len) {
    str << (len.value * static_cast<double>(R::num)) / static_cast<double>(R::den) << "m";
    return str;
}*/

template<Ratio R>
template<Ratio O>
constexpr Length<O> Length<R>::in() const {
    if constexpr (std::ratio_equal_v<R, O>) {
        return *this;
    } else {
        using Ratio = std::ratio_divide<R, O>;
        return Length<O>{ (value * static_cast<double>(Ratio::num)) / static_cast<double>(Ratio::den) };
    }
}

int main() {
    Length x1 = Length{ 1316.5 };
    Length x2 = -2'000'000.9_m;
    Length x3 = 2_m;
    Length<std::kilo> x4{ 2 }; // ok
    // x1=x1+1; // does not compile
    // LengthInMeter x4 = 1316.5; // does not compile

    Length<std::kilo> b = x1 + x3.inKm();

    std::cout << (double)b << " km == " << b.in<std::ratio<1>>() << " m\n";

    std::cout << x1 + x4 << '\n';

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
