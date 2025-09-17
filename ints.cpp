#include <cstdint>
#include <limits>
#include <utility>
#include <array>
#include <iostream>
#include <iomanip>
#include <type_traits>
#include <cmath>

template<long long _SIZE, typename _HALF, typename _QUART>
struct uintn_t {
    _HALF hi = 0, lo = 0;

    constexpr uintn_t() = default;
    constexpr uintn_t(_HALF hi, _HALF lo) noexcept : hi(hi), lo(lo) {}
    
    // promote from uint64 to uint128
    constexpr uintn_t(unsigned long long x) noexcept : hi(0), lo(x) {}
    // demote from uint128 to unsigned arithmatic type
    template <class T, std::enable_if_t<std::is_integral_v<T> && std::is_unsigned_v<T>, int> = 0>
    explicit constexpr operator T() const noexcept { return static_cast<T>(lo); }
    
    friend constexpr uintn_t operator+(uintn_t a, uintn_t b) noexcept {
        _HALF loSum = a.lo + b.lo;
        bool loCarry = loSum < a.lo;
         
        return uintn_t(a.hi + b.hi + loCarry, loSum);
    }
    constexpr uintn_t& operator+=(uintn_t other) noexcept {
        uintn_t temp = *this + other;
        hi = temp.hi;
        lo = temp.lo;
        return *this;
    }
    constexpr uintn_t& operator++() noexcept {
        return *this += 1;
    }
    constexpr uintn_t operator++(int) noexcept {
        uintn_t tmp = *this;
        ++(*this);
        return tmp;
    }

    friend constexpr uintn_t operator-(uintn_t a, uintn_t b) noexcept {
        _HALF loSub = a.lo - b.lo;
        bool loBorrow = a.lo < b.lo;

        return uintn_t(a.hi - b.hi - loBorrow, loSub);
    }
    constexpr uintn_t& operator-=(uintn_t other) noexcept {
        uintn_t temp = *this - other;
        hi = temp.hi;
        lo = temp.lo;
        return *this;
    }
    constexpr uintn_t& operator--() noexcept {
        return *this -= 1;
    }
    constexpr uintn_t operator--(int) noexcept {
        uintn_t tmp = *this;
        --(*this);
        return tmp;
    }

    friend constexpr uintn_t operator*(uintn_t a, uintn_t b) noexcept {
        std::array<_QUART, 4> aParts = {
            static_cast<_QUART>(a.hi >> _SIZE / 4),
            static_cast<_QUART>(a.hi),
            static_cast<_QUART>(a.lo >> _SIZE / 4),
            static_cast<_QUART>(a.lo),
        };

        std::array<_QUART, 4> bParts = {
            static_cast<_QUART>(b.hi >> _SIZE / 4),
            static_cast<_QUART>(b.hi),
            static_cast<_QUART>(b.lo >> _SIZE / 4),
            static_cast<_QUART>(b.lo),
        };

        _HALF lo = bParts[3] * aParts[3]
                    + bParts[3] * aParts[2] + bParts[2] * aParts[3];
        
        _HALF hi = bParts[3] * aParts[1] + bParts[2] * aParts[2] + bParts[1] * aParts[3]
                    + bParts[3] * aParts[0] + bParts[2] * aParts[1] + bParts[1] * aParts[2] + bParts[0] * aParts[3];

        hi += lo >> _SIZE / 4; // add the overflow from lo to hi

        return uintn_t(hi, lo);
    }
    constexpr uintn_t& operator*=(uintn_t other) noexcept {
        uintn_t temp = *this * other;
        hi = temp.hi;
        lo = temp.lo;
        return *this;
    }

    friend constexpr uintn_t operator/(uintn_t a, uintn_t b) noexcept {
        if (b == 0) {
            return 0; // div by zero is undef behaviour
        }

        uintn_t c;
        c = 0;

        while(a >= b) {
            a -= b;
            c += 1;
        }
        return c;
    }
    constexpr uintn_t& operator/=(uintn_t other) noexcept {
        uintn_t temp = *this / other;
        hi = temp.hi;
        lo = temp.lo;
        return *this;
    }

    friend constexpr uintn_t operator%(uintn_t a, uintn_t b) noexcept {
        if (b == 0) {
            return 0; // div by zero is undef behaviour
        }

        while(a >= b) {
            a -= b;
        }
        return a;
    }
    constexpr uintn_t& operator%=(uintn_t other) noexcept {
        uintn_t temp = *this % other;
        hi = temp.hi;
        lo = temp.lo;
        return *this;
    }

    friend constexpr uintn_t operator|(uintn_t a, uintn_t b) noexcept{
        return uintn_t(a.hi | b.hi, a.lo | b.lo);
    }
    friend constexpr uintn_t operator&(uintn_t a, uintn_t b) noexcept{
        return uintn_t(a.hi & b.hi, a.lo & b.lo);
    }
    friend constexpr uintn_t operator^(uintn_t a, uintn_t b) noexcept{
        return uintn_t(a.hi ^ b.hi, a.lo ^ b.lo);
    }
    friend constexpr uintn_t operator~(uintn_t a) noexcept {
        return uintn_t(~a.hi, ~a.lo);
    }
    friend constexpr uintn_t operator<<(uintn_t a, unsigned int s) noexcept {
        // s is an int because we wont have an int largert than 2,147,483,647
        _HALF carry = a.lo >> (_SIZE / 2 - s);
        return uintn_t((a.hi << s) + carry, a.lo << s);
    }
    friend constexpr uintn_t operator>>(uintn_t a, unsigned int s) noexcept {
        // s is an int because we wont have an int largert than 2,147,483,647
        _HALF carry = a.hi << (_SIZE / 2 - s);
        return uintn_t(a.hi >> s, (a.lo >> s) + carry);
    }

    constexpr uintn_t& operator|=(const uintn_t& b) noexcept {
        hi |= b.hi; lo |= b.lo; return *this;
    }
    constexpr uintn_t& operator&=(const uintn_t& b) noexcept {
        hi &= b.hi; lo &= b.lo; return *this;
    }
    constexpr uintn_t& operator^=(const uintn_t& b) noexcept {
        hi ^= b.hi; lo ^= b.lo; return *this;
    }
    constexpr uintn_t& operator<<=(unsigned int s) noexcept {
        _HALF carry = lo >> (_SIZE / 2 - s);
        hi = (hi << s) + carry;
        lo <<= s;
        return *this;
    }
    constexpr uintn_t& operator>>=(unsigned int s) noexcept {
        _HALF carry = hi << (_SIZE / 2 - s);
        lo = (lo >> s) + carry;
        hi >>= s;
        return *this;
    }

    friend constexpr bool operator==(const uintn_t& a, const uintn_t& b) noexcept {
        return a.hi == b.hi && a.lo == b.lo;
    }
    friend constexpr bool operator!=(const uintn_t& a, const uintn_t& b) noexcept {
        return a.hi != b.hi || a.lo != b.lo;
    }
    friend constexpr bool operator>(const uintn_t& a, const uintn_t& b) noexcept {
        return (a.hi != b.hi) ? (a.hi > b.hi) : (a.lo > b.lo);
    }
    friend constexpr bool operator<(const uintn_t& a, const uintn_t& b) noexcept {
        return (a.hi != b.hi) ? (a.hi < b.hi) : (a.lo < b.lo);
    }
    friend constexpr bool operator>=(const uintn_t& a, const uintn_t& b) noexcept {
        return (a.hi != b.hi) ? (a.hi >= b.hi) : (a.lo >= b.lo);
    }
    friend constexpr bool operator<=(const uintn_t& a, const uintn_t& b) noexcept {
        return (a.hi != b.hi) ? (a.hi <= b.hi) : (a.lo <= b.lo);
    }

    friend uintn_t pow(uintn_t x, uintn_t n) {
        if (n == 0) {
            return 1;
        }
        if (x == 0) {
            return 0;
        }

        uintn_t y = 1;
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

    friend std::ostream& operator<<(std::ostream& os, uintn_t n) noexcept {
        std::string out;

        constexpr long double LOG10_2 = 0.30102999566398119521373889472449L;

        int maxDigits = floor(_SIZE * LOG10_2) + 1;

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

typedef uintn_t<128,        uint64_t,       uint32_t>       uint128_t;
typedef uintn_t<256,        uint128_t,      uint64_t>       uint256_t;
typedef uintn_t<512,        uint256_t,      uint128_t>      uint512_t;
typedef uintn_t<1024,       uint512_t,      uint256_t>      uint1024_t;
typedef uintn_t<2048,       uint1024_t,     uint512_t>      uint2048_t;
typedef uintn_t<4096,       uint2048_t,     uint1024_t>     uint4096_t;
typedef uintn_t<8192,       uint4096_t,     uint2048_t>     uint8192_t;
typedef uintn_t<16384,      uint8192_t,     uint4096_t>     uint16384_t;
typedef uintn_t<32768,      uint16384_t,    uint8192_t>     uint32768_t;
typedef uintn_t<65536,      uint32768_t,    uint16384_t>    uint65536_t;
// typedef uintn_t<131072,     uint65536_t,    uint32768_t>    uint131072_t;
// typedef uintn_t<262144,     uint131072_t,   uint65536_t>    uint262144_t;
// typedef uintn_t<524288,     uint262144_t,   uint131072_t>   uint524288_t;
// typedef uintn_t<1048576,    uint524288_t,   uint262144_t>   uint1048576_t;
// typedef uintn_t<2097152,     uint1048576_t,  uint524288_t>   uint2097152_t;
// typedef uintn_t<4194304,     uint2097152_t,  uint1048576_t>  uint4194304_t;
// typedef uintn_t<8388608,     uint4194304_t,  uint2097152_t>  uint8388608_t;
// typedef uintn_t<16777216,    uint8388608_t,  uint4194304_t>  uint16777216_t;
// typedef uintn_t<33554432,    uint16777216_t, uint8388608_t>  uint33554432_t;
// typedef uintn_t<67108864,    uint33554432_t, uint16777216_t> uint67108864_t;
// typedef uintn_t<134217728,   uint67108864_t, uint33554432_t> uint134217728_t;
// typedef uintn_t<268435456,    uint134217728_t,  uint67108864_t>   uint268435456_t;
// typedef uintn_t<536870912,    uint268435456_t,  uint134217728_t>  uint536870912_t;
// typedef uintn_t<1073741824,   uint536870912_t,  uint268435456_t>  uint1073741824_t;
// typedef uintn_t<2147483648,   uint1073741824_t, uint536870912_t>  uint2147483648_t;
// typedef uintn_t<4294967296,   uint2147483648_t, uint1073741824_t> uint4294967296_t;
// typedef uintn_t<8589934592,   uint4294967296_t, uint2147483648_t> uint8589934592_t;

int main(void) {
    uint65536_t a = 10;
    uint65536_t b = 28;

    //std::cout << a + b << std::endl;
}