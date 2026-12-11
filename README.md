# Parallel-Computing

C++ coursework examples for a parallel computing class. The OpenMP examples demonstrate how a team of threads starts, synchronizes, and shares loop iterations.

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

- [`hello_omp.cpp`](C%2B%2B/hello_omp.cpp) requests four threads and prints the actual team size, followed by one greeting per thread. A barrier ensures the team size appears first, and a critical section keeps each greeting intact. Greeting order can vary.
- [`pragma_for.cpp`](C%2B%2B/pragma_for.cpp) adds two initialized arrays of 100 integers. OpenMP assigns static chunks of 25 indices to the team. With four threads, indices 0–24 go to thread 0, indices 25–49 to thread 1, and so on. The program prints the assignment for each index and checks all 100 sums.
