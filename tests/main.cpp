#include <romfs/romfs.hpp>

#include <string_view>

int main() {
    const auto &resource = romfs::get("hello.txt");
    const std::string_view content(resource.data<char>(), resource.size());

    return content != "Hello, romfs!\n" && content != "Hello, romfs!\r\n";
}
