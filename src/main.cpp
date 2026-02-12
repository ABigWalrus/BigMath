#include <array>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <ostream>
#include <tuple>
#include <vector>

using Base = uint64_t;
const uint64_t BASE_MAX = UINT64_MAX;

struct BigInt {
    public:
        void add_digits(Base digit);
        void set_digit(Base digit, uint32_t index);
        void print();

        constexpr static Base get_base() { return _base; };

        Base operator[](uint32_t idx) { return _digits[idx]; };

        BigInt();
        BigInt(uint32_t capacity);
        BigInt(const std::vector<Base> &digits);

    private:
        std::vector<Base> _digits;
        constexpr static Base _base = BASE_MAX;
};

void BigInt::add_digits(Base digit) {
    _digits.push_back(digit);
}

void BigInt::set_digit(Base digit, uint32_t index) {
    _digits[index] = digit;
}

BigInt::BigInt():_digits{} {}

BigInt::BigInt(uint32_t capacity):_digits{} { _digits.resize(capacity); }

BigInt::BigInt(const std::vector<Base> &digits):_digits{} {
    _digits.reserve(digits.size());
    for(const auto &digit : digits) {
        _digits.push_back(digit);
    }
};

void BigInt::print() {
    std::cout << "[";
    for(const auto &digit: _digits) {
        std::cout << digit << ", ";
    }
    std::cout << "]" << std::endl;
}

std::tuple<BigInt, Base> add(BigInt &a, BigInt &b, Base carry_in) {
    Base carry = carry_in;

    BigInt c{4};
    for(int i = 0; i < 4; ++i) {
        uint16_t s = a[i] + b[i] + carry;
        carry = s / a.get_base();
        c.set_digit(s % a.get_base(), i);
    }

    return std::make_tuple(c, carry);
}

int main() {
    BigInt test{{10, 10, 10, 10}};
    BigInt test1{{10, 10, 10, 10}};

    auto [result, carry] = add(test, test1, 0);

    test.print();
    test1.print();

    result.print();

    return 0;
}
