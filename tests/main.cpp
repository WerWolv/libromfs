#include <romfs/romfs.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <string_view>

int main(int argc, char **argv) {
    if (argc != 2)
        return 1;

    const std::string_view test = argv[1];
    if (test == "text") {
        const auto &resource = romfs::get("hello.txt");
        const std::string_view content(resource.data<char>(), resource.size());
        return content != "Hello, romfs!\n" && content != "Hello, romfs!\r\n";
    }

    if (test == "binary") {
        const auto &binary = romfs::get("binary.bin");
        const auto bytes = binary.span<std::uint8_t>();
        constexpr std::array<std::uint8_t, 6> expected = { 0x00, 0x0a, 0x0d, 0x80, 0xff, 0x42 };
        return !std::ranges::equal(bytes, expected);
    }

    return 1;
}
