module;
export module bar;
import std;
export namespace bar {
void print_line(std::string_view sv) {
    std::cout << sv << "\n";
}
} // namespace bar
