#include <iostream>
#include <meta>
#include <nlohmann/json.hpp>
#include <ranges>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>

namespace meta = std::meta;
using std::string_view;
using json = nlohmann::ordered_json;

struct Rename {
    char name[255];
    bool operator==(const Rename&) const = default;
};
struct Skip {
    bool operator==(const Skip&) const = default;
};

enum class Role { guest, user, admin };

struct Address {
    std::string city;
    std::string street;
};

struct User {
    [[= Rename{"user_id"}]] int id;
    std::string username;
    [[= Skip{}]] std::string cached_token;
    Role role;
    Address address;
    std::vector<int> sizes; 
};

consteval bool skip(meta::info m) { return meta::annotation_of_type<Skip>(m).has_value(); }

consteval string_view json_key(meta::info m) {
    if (auto r = meta::annotation_of_type<Rename>(m))
        return std::define_static_string(string_view(r->name));
    return meta::identifier_of(m);
}

template <class T>
concept reflectable_struct = std::is_class_v<T> && std::is_aggregate_v<T> && !std::ranges::range<T>;

template <reflectable_struct T>
void to_json(json& j, const T& obj) {
    std::cout << "to_json(" << meta::identifier_of(^^T) << ")" << std::endl;
    j = json::object();
    constexpr auto ctx = meta::access_context::current();
    template for (constexpr auto m :
                  std::define_static_array(meta::nonstatic_data_members_of(^^T, ctx))) {
        if constexpr (!skip(m)) j[std::string(json_key(m))] = obj.[:m:];  // recurses via ADL
    }
}

template <class T>
concept enum_value = std::is_enum_v<T>;

template <enum_value E>
void to_json(json& j, E e) {
    std::cout << "to_json(" << meta::identifier_of(^^E) << ")" << std::endl;
    template for (constexpr auto en : std::define_static_array(meta::enumerators_of(^^E))) {
        if (e == [:en:]) {
            j = std::string(meta::identifier_of(en));
            return;
        }
    }
    j = std::to_underlying(e);
}

int main() {
    Address a{"Cuxhaven", "Strandstraße"};
    User u{4, "Hans", "secret", Role::admin, a, {1,2,3,4,5}};

    std::cout << json(u).dump() << std::endl;
}