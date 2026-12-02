#pragma once

#include <filesystem>
#include <string>
#include <vector>

namespace fs = std::filesystem;

class FileManager {
  public:
    FileManager();
    void enter_directory(const std::string &selected);
    void go_up();
    std::vector<std::string> current_files();

  private:
    fs::path current_folder;
    bool is_audio_file(const fs::path &p) const;
    bool is_hidden_dir(const fs::path &p) const;
    std::vector<std::string> list_dir(const std::string &path) const;
    std::vector<std::string> files;
};
