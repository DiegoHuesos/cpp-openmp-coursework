#include <iostream>
#include <omp.h>

int main() {
    constexpr int requested_threads = 4;
    omp_set_dynamic(0);
    omp_set_num_threads(requested_threads);

    #pragma omp parallel
    {
        const int thread_id = omp_get_thread_num();

        // The primary thread announces the actual team size.
        #pragma omp master
        {
            std::cout << "Team size: " << omp_get_num_threads() << '\n';
        }

        // Every greeting must come after the announcement.
        #pragma omp barrier
        #pragma omp critical
        {
            std::cout << "Hello from thread " << thread_id << '\n';
        }
    }
}
