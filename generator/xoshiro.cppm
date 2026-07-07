module;
#include <cstdint>
#include <cmath>
#include <numbers>
#include <optional>
export module generator.xoshiro;

export namespace brc::gen {

    class Xoshiro256StarStar {
    private:
        uint64_t s[4];
        std::optional<double> spare;

        static inline uint64_t rotl(const uint64_t x, int k) {
            return (x << k) | (x >> (64 - k));
        }

    public:
        explicit Xoshiro256StarStar(uint64_t seed) {
            uint64_t z = seed;
            for (int i = 0; i < 4; i++) {
                z = (z + 0x9E3779B97F4A7C15ULL);
                uint64_t x = z;
                x = (x ^ (x >> 30)) * 0xBF58476D1CE4E5B9ULL;
                x = (x ^ (x >> 27)) * 0x94D049BB133111EBULL;
                s[i] = x ^ (x >> 31);
            }
        }

        uint64_t next_u64() {
            const uint64_t result = rotl(s[1] * 5, 7) * 9;
            const uint64_t t = s[1] << 17;

            s[2] ^= s[0];
            s[3] ^= s[1];
            s[1] ^= s[2];
            s[0] ^= s[3];

            s[2] ^= t;
            s[3] = rotl(s[3], 45);

            return result;
        }

        double next_f64() {
            return (next_u64() >> 11) * (1.0 / (1ULL << 53));
        }

        double next_gaussian() {
            if (spare.has_value()) {
                double val = spare.value();
                spare.reset();
                return val;
            }

            double u1 = std::fmax(next_f64(), 2.2250738585072014e-308); // f64::MIN_POSITIVE
            double u2 = next_f64();
            double r = std::sqrt(-2.0 * std::log(u1));
            double theta = 2.0 * std::numbers::pi * u2;
            
            spare = r * std::sin(theta);
            return r * std::cos(theta);
        }

        size_t next_usize(size_t bound) {
            // Lemire's nearly-divisionless bounded integer
            // Isolate the GCC hardware extension cleanly into a type alias
            __extension__ using uint128_t = unsigned __int128;
            
            uint128_t m = static_cast<uint128_t>(next_u64()) * bound;
            return static_cast<size_t>(m >> 64);
        }
    };
}
