#include "config.hpp"
#include "log.hpp"
#include <cstdlib>
#include <exception>
#include <filesystem>
#include <stdexcept>
#include <string_view>

using path = std::filesystem::path;

// Can throw runtime_error
static path get_home_path() {
    const char *home = std::getenv("HOME");
    if (!home) {
        throw std::runtime_error("HOME environment variable is not set");
    }
    return path(home);
}

static path get_config_path() {
    const std::filesystem::path home_path = []{
        try {
            return get_home_path();
        } catch (const std::exception& e) {
            log::error(e.what());
            std::exit(1);
        }
    }();

    return home_path / ".config" / "template";
}

namespace config {
bool config_exists() {
    const path config_path = get_config_path();

    return std::filesystem::exists(config_path);
};
void build_config(const path &path) {
    std::filesystem::create_directories(path);
}

// Can throw runtime_error
const path get_config_file_path(std::string_view template_name) {
    const path config_path = get_config_path();
    const path file_path = config_path / template_name;

    if (!std::filesystem::exists(file_path)) {
        throw std::runtime_error("This template file doesn't exist!");
    }
    if (!std::filesystem::is_regular_file(file_path)) {
        throw std::runtime_error("Unreadable template file!");
    }

    return file_path;
}

void handle_config() {
    const path config_path = get_config_path();
    if (!config_exists() || !std::filesystem::is_directory(config_path)) {
        build_config(config_path);
    }
}
} // namespace config
