#include "config.hpp"
#include <cstdlib>
#include <filesystem>
#include <stdexcept>
#include <string_view>

using path = std::filesystem::path;

static path get_home_path() {
    const char *home = std::getenv("HOME");
    if (!home) {
        throw std::runtime_error("HOME environment variable is not set");
    }
    return path(home);
}

static path get_config_path() {
    const path home_path = get_home_path();
    const path config_path = home_path / ".config" / "template";
    return config_path;
}

namespace config {
bool config_exists() {
    const path config_path = get_config_path();

    return std::filesystem::exists(config_path);
};
void build_config(const path &path) {
    std::filesystem::create_directories(path);
}
const path get_config_file_path(std::string_view &template_name) {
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
}
