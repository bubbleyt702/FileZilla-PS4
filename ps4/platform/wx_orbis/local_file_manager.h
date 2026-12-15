#pragma once

#include <string>
#include <vector>
#include <cstdint>
#include <cstddef>

struct LocalEntry {
    std::string name;
    bool directory = false;
    std::uint64_t size = 0;
};

class LocalFileManager {
public:
    LocalFileManager();
    bool Refresh();
    bool EnterSelected();
    bool GoParent();
    void MoveSelection(int delta);
    const std::string& Path() const { return path_; }
    const std::string& Error() const { return error_; }
    const std::vector<LocalEntry>& Entries() const { return entries_; }
    std::size_t Selection() const { return selected_; }
    bool Empty() const { return entries_.empty(); }

private:
    std::string path_;
    std::string error_;
    std::vector<LocalEntry> entries_;
    std::size_t selected_ = 0;
};
