#include "config.hpp"
#include "log.hpp"
#include <filesystem>
#include <exception>

void display_help_message() {

}

int main(int argc, const char **argv) {
    config::handle_config();

    std::string target_template;
    if (argc >= 2) {
        target_template = std::string(argv[1]);
    }

    if (target_template.empty()) {
        display_help_message();
        return 0;
    }

    std::filesystem::path config_file_path;
    try {
        config_file_path = config::get_config_file_path(target_template);
    } catch (const std::exception &e) {
        log::error(e.what());
        return 2;
    }

    std::filesystem::copy(
        config_file_path,
        std::filesystem::current_path() / config_file_path.filename(),
        std::filesystem::copy_options::overwrite_existing
    );

	return 0;
}
