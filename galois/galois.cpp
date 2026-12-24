import std;
import fmt;

using usize = std::size_t;
using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;

constexpr bool is_prime(usize n) {
    if (n < 2)
        return false;

    if (n % 2 == 0)
        return n == 2;

    for (usize i = 3; i <= n / i; i += 2) {
        if (n % i == 0)
            return false;
    }

    return true;
}

template <usize N, typename value_type = u32>
struct Galois {
    static_assert(N != 0);
    static_assert(is_prime(N), "Field modulus must be prime");

    constexpr Galois(value_type val) : m_val(val % N) {
    }

    constexpr Galois operator+(Galois other) const {
        return Galois(m_val + other.m_val);
    }

    constexpr Galois operator-(Galois other) const {
        return Galois(m_val - other.m_val);
    }

    constexpr Galois operator*(Galois other) const {
        return Galois(m_val * other.m_val);
    }

    constexpr value_type value() const {
        return m_val;
    }

  private:
    value_type m_val;
};

template <usize N, typename value_type>
auto format_as(const Galois<N, value_type>& g) {
    return fmt::format("{}", (g.value()));
}

int main() {
    using GF = Galois<7>;
    {
        // Addition
        constexpr auto a = GF{12} + GF{1};
        constexpr auto b = GF{4} + GF{2};
        constexpr auto c = a + b;
        static_assert(c.value() == 5);
        fmt::println("{} + {} = {}", a, b, c);
    }

    {
        // Multiplication
        auto a = GF{13} * GF{2};
        auto b = GF{3} + GF{2};
        auto c = a * b;
        fmt::println("{} * {} = {}", a, b, c);
    }

    {
        // N must be prime
        Galois<3>{0};
        //Galois<4>{0};
    }
}