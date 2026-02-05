#include <array>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <ostream>
#include <tuple>
#include <vector>

struct BigInt {
    public:
        void add_digits(uint64_t digit);
        void set_digit(uint64_t digit, uint32_t index);
        void print();

        constexpr static uint64_t get_base() { return _base; };

        BigInt();
        BigInt(uint64_t capacity);
        BigInt(const std::vector<uint64_t> &digits);

    private:
        std::vector<uint64_t> _digits;
        constexpr static uint64_t _base = UINT64_MAX;
};

void BigInt::add_digits(uint64_t digit) {
    _digits.push_back(digit);
}

void BigInt::set_digit(uint64_t digit, uint32_t index) {
    _digits[index] = digit;
}

BigInt::BigInt():_digits{} {}

BigInt::BigInt(uint64_t capacity):_digits{} {_digits.resize(capacity); }

BigInt::BigInt(const std::vector<uint64_t> &digits):_digits{digits.size()} {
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

// std::tuple<BigInt, uint16_t> add(BigInt &a, BigInt &b, uint16_t carry_in) {
//     uint16_t carry = carry_in;
//
//     BigInt c{};
//     for(int i = 0; i < 4; ++i) {
//         uint16_t s = a.digits[i] + b.digits[i] + carry;
//         carry = s / a.base;
//         c.digits[i] = s % a.base;
//     }
//
//     return std::make_tuple(c, carry);
// }

int main() {
    BigInt test{10};
    test.print();

    return 0;
}
