#include "local_file_manager.h"

#include <algorithm>
#include <cerrno>
#include <cstring>
#include <dirent.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

namespace {
std::string Join(const std::string& base, const std::string& name) {
    return (base.empty() || base.back() != '/') ? base + "/" + name : base + name;
}

bool ValidName(const std::string& name) {
    return !name.empty() && name != "." && name != ".." &&
           name.find('/') == std::string::npos &&
           name.find(char(0)) == std::string::npos;
}
}

LocalFileManager::LocalFileManager() {
    // Start at the filesystem root so the user can browse all mounted locations.
    // /data is only one directory and may be empty on a given PS4 setup.
    path_ = "/";
    if (!Refresh()) {
        // Fall back to the app data directory if the root cannot be enumerated.
        if (access("/data", R_OK | X_OK) == 0) {
            path_ = "/data";
            Refresh();
        }
    }
}

bool LocalFileManager::SetError(const std::string& message) {
    error_ = message;
    return false;
}

bool LocalFileManager::Refresh() {
    entries_.clear();
    error_.clear();
    DIR* dir = opendir(path_.c_str());
    if (!dir) {
        error_ = std::string("Cannot open directory: ") + std::strerror(errno);
        selected_ = 0;
        return false;
    }

    while (dirent* item = readdir(dir)) {
        const std::string name(item->d_name);
        if (name == "." || name == "..") continue;
        const std::string full = Join(path_, name);
        struct stat info{};
        if (lstat(full.c_str(), &info) != 0) continue;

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
    path_ = Join(path_, entry.name);
    selected_ = 0;
    return Refresh();
}

bool LocalFileManager::GoParent() {
    if (path_.empty() || path_ == "/") return false;
    while (path_.size() > 1 && path_.back() == '/') path_.pop_back();
    const std::size_t slash = path_.find_last_of('/');
    if (slash == std::string::npos || slash == 0) path_ = "/";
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

std::string LocalFileManager::SelectedPath() const {
    if (entries_.empty() || selected_ >= entries_.size()) return {};
    return Join(path_, entries_[selected_].name);
}

bool LocalFileManager::CreateDirectory(const std::string& name) {
    error_.clear();
    if (!ValidName(name)) return SetError("Invalid folder name");
    const std::string target = Join(path_, name);
    if (mkdir(target.c_str(), 0777) != 0)
        return SetError(std::string("Create folder failed: ") + std::strerror(errno));
    return Refresh();
}

bool LocalFileManager::RenameSelected(const std::string& newName) {
    error_.clear();
    if (entries_.empty() || selected_ >= entries_.size())
        return SetError("Select an item first");
    if (!ValidName(newName)) return SetError("Invalid name");
    const std::string destination = Join(path_, newName);
    struct stat info{};
    if (lstat(destination.c_str(), &info) == 0)
        return SetError("An item with that name already exists");
    if (errno != ENOENT) return SetError(std::string("Cannot check destination: ") + std::strerror(errno));
    if (rename(SelectedPath().c_str(), destination.c_str()) != 0)
        return SetError(std::string("Rename failed: ") + std::strerror(errno));
    return Refresh();
}

bool LocalFileManager::DeleteSelected() {
    error_.clear();
    if (entries_.empty() || selected_ >= entries_.size())
        return SetError("Select an item first");
    const LocalEntry entry = entries_[selected_];
    const std::string target = SelectedPath();
    const int result = entry.directory ? rmdir(target.c_str()) : unlink(target.c_str());
    if (result != 0) {
        if (entry.directory && (errno == ENOTEMPTY || errno == EEXIST))
            return SetError("Folder is not empty");
        return SetError(std::string("Delete failed: ") + std::strerror(errno));
    }
    return Refresh();
}

bool LocalFileManager::CopySelectedTo(const std::string& destinationDirectory, bool move) {
    if (entries_.empty() || selected_ >= entries_.size())
        return SetError("Select an item first");
    return TransferPathTo(SelectedPath(), destinationDirectory, move);
}

bool LocalFileManager::TransferPathTo(const std::string& source, const std::string& destinationDirectory, bool move) {
    error_.clear();
    struct stat sourceInfo{};
    if (lstat(source.c_str(), &sourceInfo) != 0)
        return SetError(std::string("Source not found: ") + std::strerror(errno));
    if (!S_ISREG(sourceInfo.st_mode))
        return SetError("Only regular files can be copied or moved");

    const std::size_t slash = source.find_last_of('/');
    const std::string name = slash == std::string::npos ? source : source.substr(slash + 1);
    if (!ValidName(name)) return SetError("Invalid source filename");
    const std::string destination = Join(destinationDirectory, name);
    struct stat existing{};
    if (lstat(destination.c_str(), &existing) == 0)
        return SetError("Destination already exists; overwrite is disabled");
    if (errno != ENOENT)
        return SetError(std::string("Cannot check destination: ") + std::strerror(errno));

    const int input = open(source.c_str(), O_RDONLY);
    if (input < 0) return SetError(std::string("Open source failed: ") + std::strerror(errno));
    const int output = open(destination.c_str(), O_WRONLY | O_CREAT | O_EXCL, sourceInfo.st_mode & 0777);
    if (output < 0) {
        const std::string why = std::strerror(errno);
        close(input);
        return SetError("Create destination failed: " + why);
    }

    char buffer[64 * 1024];
    bool ok = true;
    while (ok) {
        const ssize_t count = read(input, buffer, sizeof(buffer));
        if (count == 0) break;
        if (count < 0) {
            if (errno == EINTR) continue;
            ok = false;
            break;
        }
        ssize_t written = 0;
        while (written < count) {
            const ssize_t part = write(output, buffer + written, static_cast<std::size_t>(count - written));
            if (part < 0 && errno == EINTR) continue;
            if (part <= 0) { ok = false; break; }
            written += part;
        }
    }
    if (close(input) != 0) ok = false;
    if (close(output) != 0) ok = false;
    if (!ok) {
        unlink(destination.c_str());
        return SetError(std::string("Copy failed: ") + std::strerror(errno));
    }
    if (move && unlink(source.c_str()) != 0) {
        unlink(destination.c_str());
        return SetError(std::string("Move cleanup failed: ") + std::strerror(errno));
    }
    return Refresh();
}
