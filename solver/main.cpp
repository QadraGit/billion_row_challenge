#include <iostream>
#include <stdexcept>

import solver.mmap_file;
import solver.engine;

int main(int argc, char* argv[]) {
    const char* filepath = (argc > 1) ? argv[1] : "measurements.txt";

    try {
        brc::solver::MmapFile file(filepath);
        
        // Pass only raw pointers. Guaranteed safe.
        brc::solver::execute_and_print(file.data(), file.size());

    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
