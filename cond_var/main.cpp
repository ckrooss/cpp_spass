#include "Expensive.h"
import std;

using namespace std::literals::chrono_literals;

constexpr int NTHREADS = 5;
constexpr int NWORK = 100;
constexpr int BATCH = 5;

static std::mutex g_mutex;
static std::condition_variable g_cond;
static std::atomic_bool g_shutdown;
static std::vector<Expensive> g_work;

void log(const std::string& msg) {
    // Lock mutex to prevent data races on cout
    static std::mutex g_cout_mutex;
    std::scoped_lock cm{g_cout_mutex};
    std::cout << "[" << std::this_thread::get_id() << "]"
              << " " << msg << "\n";
}

std::string vec2str(const std::vector<Expensive>& data) {
    // [1,2,3] -> "[1,2,3]"
    std::string out = "[";
    for (const auto& d : data) {
        out += std::to_string(d.m_idx) + ",";
    }
    out.erase(out.end() - 1);
    out += ']';
    return out;
}

void shutdown() {
    std::scoped_lock lock{g_mutex};
    g_shutdown = true;
    g_cond.notify_all();
}

void block() {
    std::vector<Expensive> my_work{};

    while (true) {
        // Critical region -> wait for notification and pop data from vector
        {
            std::unique_lock<std::mutex> lock{g_mutex};
            if (g_shutdown) {
                break;
            }
            g_cond.wait(lock, []() { return g_shutdown || !g_work.empty(); });

            if (g_work.size() < BATCH) {
                log("some work available - taking all " + std::to_string(g_work.size()));
                my_work = std::move(g_work);
                g_work.clear();
            } else {
                log("lot of work available, taking a chunk of " + std::to_string(BATCH));
                auto it = next(g_work.begin(), BATCH);
                std::move(g_work.begin(), it, back_inserter(my_work));
                g_work.erase(g_work.begin(), it);
            }
        }

        log("Batch: " + vec2str(my_work));
        std::this_thread::sleep_for(10ms);
        my_work.clear();
    }
}

int main() {
    log("Starting...");
    g_shutdown = false;
    std::array<std::jthread, NTHREADS> threads;

    // spin up threads
    for (auto& t : threads) {
        t = std::jthread{block};
    }

    // supply some work
    for (int i = 0; i < NWORK; i++) {
        std::scoped_lock lock{g_mutex};
        g_work.emplace_back(i);
        g_cond.notify_one();
    }

    // wait for work to finish
    while (true) {
        {
            std::unique_lock lock{g_mutex};
            if (g_work.empty()) {
                break;
            }
        }
        std::this_thread::sleep_for(10ms);
        g_cond.notify_one();
    }

    shutdown();
    log("waiting for threads to finish");
}
