import std;

using std::cout;
using std::endl;
using std::this_thread::sleep_for;
using namespace std::literals::chrono_literals;

namespace {
struct Slow {
    Slow() {
        cout << "Slow::Slow()" << endl;
        sleep_for(100ms);
    }

    Slow(const Slow&) {
        cout << "Slow(const Slow&)" << endl;
        sleep_for(100ms);
    }

    Slow(Slow&&) noexcept {
        cout << "Slow(Slow&&)" << endl;
    }

    Slow& operator=(const Slow&) {
        cout << "Slow& operator=(const Slow&)" << endl;
        sleep_for(100ms);
        return *this;
    }

    Slow& operator=(Slow&&) noexcept {
        cout << "Slow& operator=(Slow&&)" << endl;
        return *this;
    }
};
} // namespace

int main() {
    cout << "Building vector..." << endl;
    std::vector<Slow> slows{10};
    cout << "done" << endl;

    cout << "Resizing vector..." << endl;
    slows.resize(10);
    cout << "done" << endl;

    cout << "Removing first..." << endl;
    slows.erase(slows.begin());
    cout << "Done" << endl;

    cout << "Starting for loop..." << endl;
    for (auto& _ : slows) {
        cout << "x";
    }
    cout << "done" << endl;
}
