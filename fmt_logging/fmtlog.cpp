#include "fmtlog.h"
import std;

namespace fmtlog {
void output(std::string_view message) {
    std::cout << message << std::endl;
}
} // namespace fmtlog