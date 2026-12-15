#include "local_file_manager.h"

#include <algorithm>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

LocalFileManager::LocalFileManager() {
    char current[4096]{};
    if (getcwd(current, sizeof(current))) path_ = current;
    else path_ = "/";
    Refresh();
}

bool LocalFileManager::Refresh() {
    entries_.clear();
    error_.clear();
    DIR* dir = opendir(path_.c_str());
    if (!dir) {
        error_ = "Cannot open this directory";
        selected_ = 0;
        return false;
    }

    while (dirent* item = readdir(dir)) {
        const std::string name(item->d_name);
        if (name == "." || name == "..") continue;

        std::string full = path_;
        if (full.empty() || full.back() != '/') full += '/';
        full += name;

        struct stat info{};
        if (stat(full.c_str(), &info) != 0) continue;

        LocalEntry entry;
        entry.name = name;
        entry.directory = S_ISDIR(info.st_mode);
        entry.size = entry.directory ? 0 : static_cast<std::uint64_t>(info.st_size);
        entries_.push_back(entry);
    }
    closedir(dir);

    std::sort(entries_.begin(), entries_.end(),
        [](const LocalEntry& a, const LocalEntry& b) {
            if (a.directory != b.directory) return a.directory > b.directory;
            return a.name < b.name;
        });

    if (entries_.empty()) selected_ = 0;
    else if (selected_ >= entries_.size()) selected_ = entries_.size() - 1;
    return true;
}

bool LocalFileManager::EnterSelected() {
    if (entries_.empty() || selected_ >= entries_.size()) return false;
    const LocalEntry& entry = entries_[selected_];
    if (!entry.directory) return false;

    if (path_.empty() || path_.back() != '/') path_ += '/';
    path_ += entry.name;
    selected_ = 0;
    return Refresh();
}

bool LocalFileManager::GoParent() {
    if (path_.empty() || path_ == "/") return false;
    while (path_.size() > 1 && path_.back() == '/') path_.pop_back();
    const std::size_t slash = path_.find_last_of('/');
    if (slash == std::string::npos) path_ = "/";
    else if (slash == 0) path_ = "/";
    else path_.resize(slash);
    selected_ = 0;
    return Refresh();
}

void LocalFileManager::MoveSelection(int delta) {
    if (entries_.empty() || delta == 0) return;
    const long long count = static_cast<long long>(entries_.size());
    long long next = static_cast<long long>(selected_) + delta;
    if (next < 0) next = 0;
    if (next >= count) next = count - 1;
    selected_ = static_cast<std::size_t>(next);
}
