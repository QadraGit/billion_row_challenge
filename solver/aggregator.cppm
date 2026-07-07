module;
#include <cstdint>
#include <cstring>
export module solver.aggregator;

export namespace brc::solver {

    inline uint64_t hash_name(const char* name, size_t len) {
        uint64_t hash = 0xcbf29ce484222325ULL;
        for (size_t i = 0; i < len; ++i) {
            hash ^= static_cast<uint8_t>(name[i]);
            hash *= 0x100000001b3ULL;
        }
        return hash;
    }

    struct StationStats {
        int64_t min_temp = 9999;
        int64_t max_temp = -9999;
        int64_t sum_temp = 0;
        uint64_t count = 0;
        char name[104] = {0}; // Fixed buffer, immune to ABI corruption
        uint32_t name_len = 0;

        void record(int16_t temp) {
            if (temp < min_temp) min_temp = temp;
            if (temp > max_temp) max_temp = temp;
            sum_temp += temp;
            count++;
        }

        void merge(const StationStats& other) {
            if (other.count == 0) return;
            if (other.min_temp < min_temp) min_temp = other.min_temp;
            if (other.max_temp > max_temp) max_temp = other.max_temp;
            sum_temp += other.sum_temp;
            count += other.count;
            if (name_len == 0) {
                name_len = other.name_len;
                std::memcpy(name, other.name, name_len + 1);
            }
        }
    };

    class ResultTable {
    private:
        static constexpr size_t CAPACITY = 16384;
        static constexpr size_t MASK = CAPACITY - 1;
        StationStats* slots; // Raw pointer to bypass vector ABI issues

    public:
        ResultTable() {
            slots = new StationStats[CAPACITY]();
        }

        ~ResultTable() {
            delete[] slots;
        }

        // Prevent copying to avoid massive accidental allocations
        ResultTable(const ResultTable&) = delete;
        ResultTable& operator=(const ResultTable&) = delete;

        // Allow moving for std::async returns
        ResultTable(ResultTable&& other) noexcept : slots(other.slots) {
            other.slots = nullptr;
        }
        
        ResultTable& operator=(ResultTable&& other) noexcept {
            if (this != &other) {
                delete[] slots;
                slots = other.slots;
                other.slots = nullptr;
            }
            return *this;
        }

        void record(const char* name, size_t len, int16_t temp) {
            uint64_t h = hash_name(name, len);
            size_t idx = h & MASK;

            while (true) {
                StationStats& slot = slots[idx];
                
                if (slot.count == 0) {
                    std::memcpy(slot.name, name, len);
                    slot.name[len] = '\0';
                    slot.name_len = len;
                    slot.record(temp);
                    return;
                }
                
                if (slot.name_len == len && std::memcmp(slot.name, name, len) == 0) {
                    slot.record(temp);
                    return;
                }

                idx = (idx + 1) & MASK;
            }
        }

        void merge(const ResultTable& other) {
            if (!other.slots) return;
            for (size_t i = 0; i < CAPACITY; ++i) {
                const auto& other_slot = other.slots[i];
                if (other_slot.count > 0) {
                    uint64_t h = hash_name(other_slot.name, other_slot.name_len);
                    size_t idx = h & MASK;
                    
                    while (true) {
                        StationStats& slot = slots[idx];
                        if (slot.count == 0 || (slot.name_len == other_slot.name_len && std::memcmp(slot.name, other_slot.name, slot.name_len) == 0)) {
                            slot.merge(other_slot);
                            break;
                        }
                        idx = (idx + 1) & MASK;
                    }
                }
            }
        }
        
        // Expose safe iterators for the main thread
        const StationStats* get_slots() const { return slots; }
        size_t get_capacity() const { return CAPACITY; }
    };
}
