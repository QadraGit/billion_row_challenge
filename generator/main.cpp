#include <iostream>
#include <string>
#include <chrono>
#include <cstdlib>

import generator.core;
import common.stations;

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "usage: gen <num_rows> [max_cities] > measurements.txt\n";
        return 2;
    }

    uint64_t num_rows = std::stoull(argv[1]);
    
    size_t max_cities = brc::common::STATIONS.size();
    if (argc >= 3) {
        max_cities = std::stoull(argv[2]);
    }

    // Generate a high entropy seed based on current system clock
    auto now = std::chrono::system_clock::now().time_since_epoch().count();
    uint64_t seed = static_cast<uint64_t>(now) ^ 0xD1B54A32D192ED03ULL;

    // Use stdout exactly like the Rust generator, redirect via shell
    brc::gen::generate_file(num_rows, max_cities, seed, stdout);

    return 0;
}
