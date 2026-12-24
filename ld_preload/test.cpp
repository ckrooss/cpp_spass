#include <assert.h>
#include "lib.hpp"
import std;

int main() {
    auto d = get_data();
    assert((*d).at(0) == "4");
}
