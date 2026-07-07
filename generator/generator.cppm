module;
#include <vector>
#include <cstdint>
#include <cstdio>
#include <cmath>
#include <algorithm>
#include <stdexcept>
#include <span>
export module generator.core;

import common.stations;
export import generator.xoshiro;

export namespace brc::gen {

    inline void write_tenths(std::vector<uint8_t>& buf, int64_t tenths) {
        int64_t v = tenths;
        if (v < 0) {
            buf.push_back('-');
            v = -v;
        }
        int64_t whole = v / 10;
        uint8_t frac = static_cast<uint8_t>(v % 10);
        
        uint8_t tmp[20];
        size_t i = sizeof(tmp);
        int64_t w = whole;
        do {
            i--;
            tmp[i] = '0' + static_cast<uint8_t>(w % 10);
            w /= 10;
        } while (w != 0);

        buf.insert(buf.end(), &tmp[i], &tmp[sizeof(tmp)]);
        buf.push_back('.');
        buf.push_back('0' + frac);
    }

    void generate_file(uint64_t num_rows, size_t max_cities, uint64_t seed, FILE* out_stream) {
        Xoshiro256StarStar rng(seed);
        
        size_t bounded_cities = std::clamp(max_cities, static_cast<size_t>(1), common::STATIONS.size());
        std::span<const common::Station> stations(common::STATIONS.data(), bounded_cities);

        // Pre-allocate a large memory buffer to minimize I/O calls
        constexpr size_t BATCH_SIZE = 100'000;
        std::vector<uint8_t> io_buffer;
        io_buffer.reserve(BATCH_SIZE * 128); // Safe upper bound for memory layout

        for (uint64_t i = 0; i < num_rows; ++i) {
            const auto& [name, mean] = stations[rng.next_usize(stations.size())];
            
            double m = mean + 10.0 * rng.next_gaussian();
            int64_t tenths = static_cast<int64_t>(std::round(m * 10.0));
            tenths = std::clamp(tenths, static_cast<int64_t>(-999), static_cast<int64_t>(999));

            // Copy name directly
            io_buffer.insert(io_buffer.end(), name.begin(), name.end());
            io_buffer.push_back(';');
            write_tenths(io_buffer, tenths);
            io_buffer.push_back('\n');

            if (i % BATCH_SIZE == 0 && i > 0) {
                std::fwrite(io_buffer.data(), 1, io_buffer.size(), out_stream);
                io_buffer.clear();
            }
        }
        
        // Write remainder
        if (!io_buffer.empty()) {
            std::fwrite(io_buffer.data(), 1, io_buffer.size(), out_stream);
        }
        std::fflush(out_stream);
    }
}
