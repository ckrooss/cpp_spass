#include <dlfcn.h>
import std;

int main(int argc, char* argv[]) {
    if (argc == 1) {
        std::cout << "Usage: " << argv[0] << " modules..." << std::endl;
        return 1;
    }
    for (int i = 1; i < argc; i++) {
        void* shared_lib = dlopen(argv[i], RTLD_LAZY);
        auto module = reinterpret_cast<void (*)()>(dlsym(shared_lib, "module"));
        if (module) {
            module();
            dlclose(shared_lib);
        } else {
            std::cout << "Error loading " << argv[i] << std::endl;
        }
    }
    return 0;
}
