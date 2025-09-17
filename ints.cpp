#include <cstdint>
#include <limits>
#include <utility>
#include <array>
#include <iostream>
#include <iomanip>
#include <type_traits>
#include <cmath>

struct uint128_t {
    uint64_t hi = 0, lo = 0;

    constexpr uint128_t() = default;
    constexpr uint128_t(uint64_t hi, uint64_t lo) noexcept : hi(hi), lo(lo) {}
    
    // promote from uint64 to uint128
    constexpr uint128_t(uint64_t x) noexcept : hi(0), lo(x) {}
    // demote from uint128 to unsigned arithmatic type
    template <class T, std::enable_if_t<std::is_integral_v<T> && std::is_unsigned_v<T>, int> = 0>
    explicit constexpr operator T() const noexcept { return static_cast<T>(lo); }
    
    friend constexpr uint128_t operator+(uint128_t a, uint128_t b) noexcept {
        uint64_t loSum = a.lo + b.lo;
        bool loCarry = loSum < a.lo;
         
        return uint128_t(a.hi + b.hi + loCarry, loSum);
    }
    constexpr uint128_t& operator+=(uint128_t other) noexcept {
        uint128_t temp = *this + other;
        hi = temp.hi;
        lo = temp.lo;
        return *this;
    }
    constexpr uint128_t& operator++() noexcept {
        return *this += 1;
    }
    constexpr uint128_t operator++(int) noexcept {
        uint128_t tmp = *this;
        ++(*this);
        return tmp;
    }

    friend constexpr uint128_t operator-(uint128_t a, uint128_t b) noexcept {
        uint64_t loSub = a.lo - b.lo;
        bool loBorrow = a.lo < b.lo;

        return uint128_t(a.hi - b.hi - loBorrow, loSub);
    }
    constexpr uint128_t& operator-=(uint128_t other) noexcept {
        uint128_t temp = *this - other;
        hi = temp.hi;
        lo = temp.lo;
        return *this;
    }
    constexpr uint128_t& operator--() noexcept {
        return *this -= 1;
    }
    constexpr uint128_t operator--(int) noexcept {
        uint128_t tmp = *this;
        --(*this);
        return tmp;
    }

    friend constexpr uint128_t operator*(uint128_t a, uint128_t b) noexcept {
        std::array<uint32_t, 4> aParts = {
            static_cast<uint32_t>(a.hi >> 32),
            static_cast<uint32_t>(a.hi),
            static_cast<uint32_t>(a.lo >> 32),
            static_cast<uint32_t>(a.lo),
        };

        std::array<uint32_t, 4> bParts = {
            static_cast<uint32_t>(b.hi >> 32),
            static_cast<uint32_t>(b.hi),
            static_cast<uint32_t>(b.lo >> 32),
            static_cast<uint32_t>(b.lo),
        };

        uint64_t lo = bParts[3] * aParts[3]
                    + bParts[3] * aParts[2] + bParts[2] * aParts[3];
        
        uint64_t hi = bParts[3] * aParts[1] + bParts[2] * aParts[2] + bParts[1] * aParts[3]
                    + bParts[3] * aParts[0] + bParts[2] * aParts[1] + bParts[1] * aParts[2] + bParts[0] * aParts[3];

        hi += lo >> 32; // add the overflow from lo to hi

        return uint128_t(hi, lo);
    }
    constexpr uint128_t& operator*=(uint128_t other) noexcept {
        uint128_t temp = *this * other;
        hi = temp.hi;
        lo = temp.lo;
        return *this;
    }

    friend constexpr uint128_t operator/(uint128_t a, uint128_t b) noexcept {
        if (b == 0) {
            return 0; // div by zero is undef behaviour
        }

        uint128_t c;
        c = 0;

        while(a >= b) {
            a -= b;
            c += 1;
        }
        return c;
    }
    constexpr uint128_t& operator/=(uint128_t other) noexcept {
        uint128_t temp = *this / other;
        hi = temp.hi;
        lo = temp.lo;
        return *this;
    }

    friend constexpr uint128_t operator%(uint128_t a, uint128_t b) noexcept {
        if (b == 0) {
            return 0; // div by zero is undef behaviour
        }

        while(a >= b) {
            a -= b;
        }
        return a;
    }
    constexpr uint128_t& operator%=(uint128_t other) noexcept {
        uint128_t temp = *this % other;
        hi = temp.hi;
        lo = temp.lo;
        return *this;
    }

    friend constexpr uint128_t operator|(uint128_t a, uint128_t b) noexcept{
        return uint128_t(a.hi | b.hi, a.lo | b.lo);
    }
    friend constexpr uint128_t operator&(uint128_t a, uint128_t b) noexcept{
        return uint128_t(a.hi & b.hi, a.lo & b.lo);
    }
    friend constexpr uint128_t operator^(uint128_t a, uint128_t b) noexcept{
        return uint128_t(a.hi ^ b.hi, a.lo ^ b.lo);
    }
    friend constexpr uint128_t operator~(uint128_t a) noexcept {
        return uint128_t(~a.hi, ~a.lo);
    }
    friend constexpr uint128_t operator<<(uint128_t a, unsigned int s) noexcept {
        // s is an int because we wont have an int largert than 2,147,483,647
        uint64_t carry = a.lo >> (64 - s);
        return uint128_t((a.hi << s) + carry, a.lo << s);
    }
    friend constexpr uint128_t operator>>(uint128_t a, unsigned int s) noexcept {
        // s is an int because we wont have an int largert than 2,147,483,647
        uint64_t carry = a.hi << (64 - s);
        return uint128_t(a.hi >> s, (a.lo >> s) + carry);
    }

    constexpr uint128_t& operator|=(const uint128_t& b) noexcept {
        hi |= b.hi; lo |= b.lo; return *this;
    }
    constexpr uint128_t& operator&=(const uint128_t& b) noexcept {
        hi &= b.hi; lo &= b.lo; return *this;
    }
    constexpr uint128_t& operator^=(const uint128_t& b) noexcept {
        hi ^= b.hi; lo ^= b.lo; return *this;
    }
    constexpr uint128_t& operator<<=(unsigned int s) noexcept {
        uint64_t carry = lo >> (64 - s);
        hi = (hi << s) + carry;
        lo <<= s;
        return *this;
    }
    constexpr uint128_t& operator>>=(unsigned int s) noexcept {
        uint64_t carry = hi << (64 - s);
        lo = (lo >> s) + carry;
        hi >>= s;
        return *this;
    }

    friend constexpr bool operator==(const uint128_t& a, const uint128_t& b) noexcept {
        return a.hi == b.hi && a.lo == b.lo;
    }
    friend constexpr bool operator!=(const uint128_t& a, const uint128_t& b) noexcept {
        return a.hi != b.hi || a.lo != b.lo;
    }
    friend constexpr bool operator>(const uint128_t& a, const uint128_t& b) noexcept {
        return (a.hi != b.hi) ? (a.hi > b.hi) : (a.lo > b.lo);
    }
    friend constexpr bool operator<(const uint128_t& a, const uint128_t& b) noexcept {
        return (a.hi != b.hi) ? (a.hi < b.hi) : (a.lo < b.lo);
    }
    friend constexpr bool operator>=(const uint128_t& a, const uint128_t& b) noexcept {
        return (a.hi != b.hi) ? (a.hi >= b.hi) : (a.lo >= b.lo);
    }
    friend constexpr bool operator<=(const uint128_t& a, const uint128_t& b) noexcept {
        return (a.hi != b.hi) ? (a.hi <= b.hi) : (a.lo <= b.lo);
    }

    friend uint128_t pow(uint128_t x, uint128_t n) {
        if (n == 0) {
            return 1;
        }
        if (x == 0) {
            return 0;
        }

        uint128_t y = 1;
        while(n > 1) {
            if (n & 1) {
                y = x * y;
                n--;
            }
            x = x * x;
            n = n >> 1;
        }
        return x * y;
    }

    friend std::ostream& operator<<(std::ostream& os, uint128_t n) noexcept {
        std::string out;

        constexpr long double LOG10_2 = 0.30102999566398119521373889472449L;

        int maxDigits = floor(128 * LOG10_2) + 1;

        int zeroCount = 0;

        for (int i = 0; i < maxDigits; i++) {
            char c = '0' + static_cast<uint8_t>((n % pow(10, i + 1)) / pow(10, i));
            out.push_back(c);
            if (c == '0') {
                zeroCount++;
            } else {
                zeroCount = 0;
            }
        }
        out.erase(out.end() - zeroCount, out.end());
        
        for (auto i = out.rbegin(); i!= out.rend(); i++) {
            os << *i;
        }
        
        return os;
    }
};

int main(void) {
    uint128_t a = 0xFF'FF'FF'FF'FF'FF'FF'FF;
    uint128_t b = 15;

    std::cout << a + b << std::endl;
}