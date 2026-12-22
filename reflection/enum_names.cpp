#include <meta>
#include <print>
#include <string_view>

enum class Role { guest, user, admin };

template <class T>
concept enum_value = std::is_enum_v<T>;

template <enum_value E>
std::string_view name(E e) {
    template for (constexpr auto en : std::define_static_array(std::meta::enumerators_of(^^E))) {
        if (e == [:en:]) {
            return std::meta::identifier_of(en);
        }
    }
    return "unknown";
}

int main() {
    std::println("Role::admin -> {}", name(Role::admin));
    std::println("39 -> {}", name(Role{39}));
}