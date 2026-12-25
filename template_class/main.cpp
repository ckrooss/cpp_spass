import std;
using std::cout;
using std::endl;
using std::string;

template <class T>
struct Container {
    Container(T content) {
        m_content = std::move(content);
    }

    T m_content;
};

void do_push_back23(auto&& container, auto&& value)
    requires requires { container.push_back(value); }
{
    container.push_back(value);
}

auto do_push_back11(auto&& container, auto&& value) -> std::void_t<decltype(container.push_back(value))> {
    container.push_back(value);
}

void do_push_back_plain(auto&& container, auto&& value) {
    container.push_back(value);
}

int main() {
    Container<double> a{2.0};
    Container<string> b{"Peter"};
    cout << a.m_content << b.m_content << endl;

    std::vector<int> v;
    do_push_back11(v, 3);
    do_push_back23(v, 3);
    do_push_back_plain(v, 3);
}
