module;
export module bar;
import std;
import baz;
export namespace bar {
void do_bar() {
    std::cout << "hello from bar" << "\n";
    baz::do_baz();
}
} // namespace bar
