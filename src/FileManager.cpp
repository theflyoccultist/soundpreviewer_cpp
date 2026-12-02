#include "FileManager.hpp"
#include <algorithm>
#include <filesystem>
#include <string>
#include <system_error>
#include <unordered_set>
#include <vector>

FileManager::FileManager() {
    current_folder = fs::current_path();
    files = list_dir(current_folder.string());
}

void FileManager::enter_directory(const std::string &selected) {
    fs::path new_path = fs::path(selected);
    if (fs::is_directory(new_path)) {
        current_folder = new_path;
        files = list_dir(current_folder.string());
    }
}

void FileManager::go_up() {
    if (current_folder.has_parent_path()) {
        current_folder = current_folder.parent_path();
        files = list_dir(current_folder.string());
    }
}

std::vector<std::string> FileManager::current_files() { return files; }

bool FileManager::is_audio_file(const fs::path &p) const {
    if (!fs::is_regular_file(p)) {
        return false;
    }

    std::string ext = p.extension().string();
    std::transform(ext.begin(), ext.end(), ext.begin(),
                   [](unsigned char c) { return std::tolower(c); });

    static const std::unordered_set<std::string> audioExts = {".wav", ".mp3", ".flac", ".ogg"};

    return audioExts.contains(ext);
}

bool FileManager::is_hidden_dir(const fs::path &p) const {
    if (!fs::is_directory(p)) {
        return false;
    }

    fs::path dirName = p.has_filename() ? p.filename() : p.parent_path().filename();
    std::string nameStr = dirName.string();

    return !nameStr.empty() && nameStr[0] == '.' && nameStr != "." && nameStr != "..";
}

std::vector<std::string> FileManager::list_dir(const std::string &path) const {
    std::vector<std::string> list_of_audio_files;
    std::error_code ec;
    fs::directory_iterator it(path, ec);

    if (ec) {
        list_of_audio_files.push_back("[Error] " + ec.message());
    }

    for (const auto &entry : it) {
        // Only add audio files or visible directories to the list
        if (is_audio_file(entry.path()) ||
            (fs::is_directory(entry.path()) && !is_hidden_dir(entry.path()))) {
            list_of_audio_files.push_back(entry.path().string());
        }
    }
    std::ranges::sort(list_of_audio_files);
    return list_of_audio_files;
}
