#include <iostream>
#include <string_view>

namespace log {
void error(std::string_view str) {
    std::cerr << "\033[31m" << "[ERROR]: " << str << "\n" << "\033[0m";
}
} // namespace log
