# C++ and OpenMP Coursework

C++ coursework examples for a parallel computing class. The OpenMP examples demonstrate how a team of threads starts, synchronizes, and shares loop iterations.

## How parallelism works

These exercises use **C++** for the programs and **OpenMP** for shared-memory parallelism. OpenMP is an API of compiler directives and runtime functions. GCC’s `-fopenmp` flag enables the directives and links the OpenMP runtime. Threads in a team run inside one process and can access shared arrays. [OpenMP overview](https://www.openmp.org/about/)

- **Thread teams.** `omp_set_num_threads(4)` requests four threads for a subsequent parallel region. `omp_get_num_threads()` reports the team that actually exists, and `omp_get_thread_num()` gives the calling thread’s ID within that team.
- **Synchronization.** In `hello_omp.cpp`, `master` lets the primary thread announce the team size. A `barrier` makes the team wait for that announcement, and `critical` lets one thread at a time print a complete greeting.
- **Loop scheduling.** In `pragma_for.cpp`, `parallel for schedule(static, 25)` distributes chunks of 25 iterations among the team in round-robin order. Each iteration writes to its own result slots. Once the loop finishes, the program reports and validates the results in index order.

## Build and run the OpenMP examples

Use GCC with OpenMP support, such as MinGW-w64 on Windows. From the repository root, run these commands in PowerShell.

~~~powershell
New-Item -ItemType Directory -Force build | Out-Null
g++ -std=c++17 -Wall -Wextra -fopenmp 'C++/hello_omp.cpp' -o build/hello_omp.exe
if ($LASTEXITCODE -ne 0) { throw 'hello_omp build failed' }
g++ -std=c++17 -Wall -Wextra -fopenmp 'C++/pragma_for.cpp' -o build/pragma_for.exe
if ($LASTEXITCODE -ne 0) { throw 'pragma_for build failed' }

.\build\hello_omp.exe
.\build\pragma_for.exe
~~~

Expect one greeting per active thread and a final `Verified all 100 sums.` message from the loop example. Greeting order can vary. With four threads, the loop assigns indices 0–24 to thread 0, 25–49 to thread 1, 50–74 to thread 2, and 75–99 to thread 3.

## Repository files

| File | Purpose |
| --- | --- |
| [`C++/arguments.cpp`](C%2B%2B/arguments.cpp) | Prints command-line arguments using `argc` and `argv`. |
| [`C++/hola_mundo.cpp`](C%2B%2B/hola_mundo.cpp) | Explores pointers, addresses, and stack and heap arrays. Its stack array is read before initialization, so those printed values are unreliable. |
| [`C++/matrix.cpp`](C%2B%2B/matrix.cpp) | Starter file with an empty `main`. |
| [`C++/matriz.cpp`](C%2B%2B/matriz.cpp) | Allocates a 2 × 4 matrix row by row, prints addresses, and releases the allocated memory. |
| [`C++/threads_omp.cpp`](C%2B%2B/threads_omp.cpp) | Shows how requesting four threads changes the maximum team size while the code outside a parallel region continues to run on one thread. |
| [`C++/hello_omp.cpp`](C%2B%2B/hello_omp.cpp) | Starts an OpenMP team and prints one synchronized greeting per thread. |
| [`C++/pragma_for.cpp`](C%2B%2B/pragma_for.cpp) | Adds two arrays, prints the thread assignment for each index, and checks all 100 sums. |
| [`C++/hello_omp`](C%2B%2B/hello_omp), [`C++/hola_mundo`](C%2B%2B/hola_mundo), and [`C++/pragma_for`](C%2B%2B/pragma_for) | Previously built ELF executables. Use the build commands above to run the current source on Windows. |
| [`C++/pruebas.sh`](C%2B%2B/pruebas.sh) | Empty shell script. |
| [`C++/.vscode/settings.json`](C%2B%2B/.vscode/settings.json) | Associates the `iostream` header with C++ in VS Code. |
| [`C++/.vscode/tasks.json`](C%2B%2B/.vscode/tasks.json) | Builds the active source file with `/usr/bin/g++` and `-fopenmp` on Linux. |
| [`LICENSE`](LICENSE) | MIT license terms. |
| [`README.md`](README.md) | Project overview, build instructions, and file index. |
