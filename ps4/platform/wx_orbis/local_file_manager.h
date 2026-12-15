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
    explicit LocalFileManager(const std::string& initialPath = "/");
    bool Refresh();
    bool EnterSelected();
    bool GoParent();
    void MoveSelection(int delta);

    bool CreateDirectory(const std::string& name);
    bool RenameSelected(const std::string& newName);
    bool DeleteSelected();
    bool CopySelectedTo(const std::string& destinationDirectory, bool move);
    bool TransferPathTo(const std::string& sourcePath, const std::string& destinationDirectory, bool move);

    std::string SelectedPath() const;
    const std::string& Path() const { return path_; }
    const std::string& Error() const { return error_; }
    const std::vector<LocalEntry>& Entries() const { return entries_; }
    std::size_t Selection() const { return selected_; }
    bool Empty() const { return entries_.empty(); }

private:
    bool SetError(const std::string& message);
    std::string path_;
    std::string error_;
    std::vector<LocalEntry> entries_;
    std::size_t selected_ = 0;
};
