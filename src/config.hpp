#ifndef CONFIG_HPP
#define CONFIG_HPP

#include <filesystem>

namespace config {
bool config_exists();
void build_config(const std::filesystem::path &path);
const std::filesystem::path get_config_file_path(std::string_view template_name);
void handle_config();
}

#endif
