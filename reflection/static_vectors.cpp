#include <meta>
#include <print>

static constexpr std::array names = {"x", "y", "z", "w", "u", "v", "a", "b", "c"};

template <typename T, int dim>
struct MakeVector {
    struct type;
    consteval {
        std::vector<std::meta::info> members;
        for (int i = 0; i < dim; i++) {
            members.push_back(std::meta::data_member_spec(^^T, {
                                                                   .name = names[i]}));
        }
        std::meta::define_aggregate(^^type, members);
    }
};

using Vec2D = MakeVector<int, 2>::type;
using Vec3D = MakeVector<int, 3>::type;
using Vec4D = MakeVector<double, 4>::type;

auto len(const auto& v) {
    int sum = 0;
    template for (const auto& it : v) {
        sum += it * it;
    }
    return std::sqrt(sum);
}

int main() {
    std::println("len of Vector(1,2) -> {}", len(Vec2D{1, 2}));
    std::println("len of Vector(3,4,5) -> {}", len(Vec3D{3, 4, 5}));
    std::println("len of Vector(6,7,8,9) -> {}", len(Vec4D{6, 7, 8, 9}));
}