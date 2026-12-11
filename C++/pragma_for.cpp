#include <array>
#include <iostream>
#include <omp.h>

int main() {
    constexpr int size = 100;
    constexpr int requested_threads = 4;
    std::array<int, size> a{}, b{}, sums{}, owners{};

    for (int i = 0; i < size; ++i) {
        a[i] = i;
        b[i] = 2 * i;
    }

    omp_set_dynamic(0);
    omp_set_num_threads(requested_threads);

    // Each iteration writes to its own array elements.
    #pragma omp parallel for schedule(static, 25)
    for (int i = 0; i < size; ++i) {
        sums[i] = a[i] + b[i];
        owners[i] = omp_get_thread_num();
    }

    // Report in index order, after all workers have finished.
    for (int i = 0; i < size; ++i) {
        if (sums[i] != 3 * i) {
            std::cerr << "Unexpected sum at index " << i << '\n';
            return 1;
        }
        std::cout << "Index " << i << ": thread " << owners[i]
                  << ", sum " << sums[i] << '\n';
    }

    std::cout << "Verified all " << size << " sums.\n";
}
