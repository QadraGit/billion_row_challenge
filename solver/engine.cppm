module;
#include <cstddef>
export module solver.engine;

export namespace brc::solver {

    // A pure primitive boundary to bypass GCC 13 Module ABI corruption
    void execute_and_print(const char* data, size_t size);

}