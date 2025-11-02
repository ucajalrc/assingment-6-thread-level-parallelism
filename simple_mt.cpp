#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <string>

// Worker function for the DAXPY loop.
// Each thread processes its own segment of the arrays.
void daxpy_worker(size_t start, size_t end, double a,
                  const std::vector<double>& x,
                  std::vector<double>& y) {
    for (size_t i = start; i < end; ++i) {
        y[i] = a * x[i] + y[i];
    }
}

int main(int argc, char* argv[]) {
    // Default configuration
    int threads = 1;
    size_t n = 10000000;    // 10 million elements
    double a = 3.0;

    // Parse optional command‑line arguments
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--threads" && i + 1 < argc) {
            threads = std::stoi(argv[++i]);
        } else if (arg == "--n" && i + 1 < argc) {
            n = std::stoull(argv[++i]);
        } else if (arg == "--a" && i + 1 < argc) {
            a = std::stod(argv[++i]);
        }
    }

    // Allocate and initialize input vectors
    std::vector<double> x(n, 1.0);
    std::vector<double> y(n, 2.0);

    // Divide the work among threads
    size_t chunk = n / threads;

    // Start timing
    auto t0 = std::chrono::high_resolution_clock::now();

    // Launch threads
    std::vector<std::thread> workers;
    for (int t = 0; t < threads; ++t) {
        size_t start = t * chunk;
        size_t end   = (t == threads - 1) ? n : start + chunk;
        workers.emplace_back(daxpy_worker, start, end, a,
                             std::cref(x), std::ref(y));
    }
    // Wait for all threads to finish
    for (auto& th : workers) {
        th.join();
    }

    // Stop timing
    auto t1 = std::chrono::high_resolution_clock::now();
    auto duration_ms = std::chrono::duration_cast<std::chrono::milliseconds>(t1 - t0).count();

    // Report results
    std::cout << "DAXPY completed with " << threads
              << " thread(s) in " << duration_ms << " ms.\n";
    std::cout << "y[0] = " << y[0] << "\n";

    return 0;
}
