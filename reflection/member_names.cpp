#include <any>
#include <meta>
#include <print>
#include <string_view>

static constexpr std::array names = {"x", "y", "z", "w", "u", "v", "a", "b", "c"};

template <typename T, int dim>
struct MakeVector {
    struct storage;
    consteval {
        std::vector<std::meta::info> members;
        for (int i = 0; i < dim; i++) {
            members.push_back(std::meta::data_member_spec(^^T, {
                                                                   .name = names[i]}));
        }
        std::meta::define_aggregate(^^storage, members);
    }

    struct type : public storage {
        using value_type = T;
    };
};

template <typename T, int dim>
using Vector = MakeVector<T, dim>::type;

using Vec2D = Vector<int, 2>;
using Vec3D = Vector<int, 3>;
using Vec4D = Vector<double, 4>;

template <typename T>
consteval auto get_members() {
    std::vector<const char*> names;
    for (auto member :
         std::meta::nonstatic_data_members_of(^^T, std::meta::access_context::current())) {
        names.push_back(std::define_static_string(std::meta::identifier_of(member)));
    }
    for (auto base : std::meta::bases_of(^^T, std::meta::access_context::current())) {
        for (auto member : std::meta::nonstatic_data_members_of(
                 std::meta::type_of(base), std::meta::access_context::current())) {
            names.push_back(std::define_static_string(std::meta::identifier_of(member)));
        }
    }
    return std::define_static_array(names);
}

template <typename T>
std::any get_member_value(const T& obj, std::string_view target_name) {
    template for (constexpr auto member :
                  std::define_static_array(std::meta::nonstatic_data_members_of(
                      ^^T, std::meta::access_context::current()))) {
        if (std::meta::identifier_of(member) == target_name) {
            return obj.[:member:];
        }
    }
    template for (constexpr auto base : std::define_static_array(
                      std::meta::bases_of(^^T, std::meta::access_context::current()))) {
        template for (constexpr auto member :
                      std::define_static_array(std::meta::nonstatic_data_members_of(
                          std::meta::type_of(base), std::meta::access_context::current()))) {
            if (std::meta::identifier_of(member) == target_name) {
                return obj.[:member:];
            }
        }
    }
    throw std::out_of_range("Member not found");
}

auto len(const auto& v) {
    int sum = 0;
    template for (const auto& it : v) { sum += it * it; }
    return std::sqrt(sum);
}

int main() {
    std::println("len of Vector(1,2) -> {}", len(Vec2D{1, 2}));
    std::println("len of Vector(3,4,5) -> {}", len(Vec3D{3, 4, 5}));
    std::println("len of Vector(6,7,8,9) -> {}", len(Vec4D{6, 7, 8, 9}));

    std::println("Members of Vec3D: {}", get_members<Vec3D>());

    Vec4D example{9, 8, 7, 6};
    for (const auto& member : get_members<Vec4D>()) {
        std::println("example.{} = {}", member,
                     std::any_cast<double>(get_member_value(example, member)));
    }
}