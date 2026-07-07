module;
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdexcept>
export module solver.mmap_file;

export namespace brc::solver {

    class MmapFile {
    private:
        int fd;
        size_t file_size;
        char* mapped_data;

    public:
        explicit MmapFile(const char* filepath) {
            fd = ::open(filepath, O_RDONLY);
            if (fd == -1) throw std::runtime_error("Failed to open file");

            struct stat sb;
            if (::fstat(fd, &sb) == -1) {
                ::close(fd);
                throw std::runtime_error("Failed to stat file");
            }
            file_size = static_cast<size_t>(sb.st_size);

            if (file_size == 0) {
                mapped_data = nullptr;
                return;
            }

            mapped_data = static_cast<char*>(::mmap(nullptr, file_size, PROT_READ, MAP_PRIVATE, fd, 0));
            if (mapped_data == MAP_FAILED) {
                ::close(fd);
                throw std::runtime_error("Failed to mmap file");
            }
            ::madvise(mapped_data, file_size, MADV_SEQUENTIAL);
        }

        ~MmapFile() {
            if (mapped_data && mapped_data != MAP_FAILED) {
                ::munmap(mapped_data, file_size);
            }
            if (fd != -1) ::close(fd);
        }

        MmapFile(const MmapFile&) = delete;
        MmapFile& operator=(const MmapFile&) = delete;

        // Return raw primitives to bypass module corruption
        [[nodiscard]] const char* data() const { return mapped_data; }
        [[nodiscard]] size_t size() const { return file_size; }
    };
}
