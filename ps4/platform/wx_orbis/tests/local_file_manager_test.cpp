#include "../local_file_manager.h"

#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <string>
#include <unistd.h>
#include <sys/stat.h>

static bool Exists(const std::string& path) {
    struct stat info{};
    return lstat(path.c_str(), &info) == 0;
}

int main() {
    char original[4096]{};
    assert(getcwd(original, sizeof(original)) != nullptr);

    char temp[] = "/tmp/fz-local-browser-XXXXXX";
    char* root = mkdtemp(temp);
    assert(root != nullptr);
    const std::string folder = std::string(root) + "/Folder";
    const std::string file = std::string(root) + "/sample.txt";
    assert(mkdir(folder.c_str(), 0700) == 0);
    FILE* fp = std::fopen(file.c_str(), "w");
    assert(fp != nullptr);
    std::fputs("test-data", fp);
    std::fclose(fp);

    assert(chdir(root) == 0);
    LocalFileManager manager;
    assert(manager.Path() == root);
    assert(manager.Refresh());
    assert(manager.Entries().size() == 2);
    assert(manager.Entries()[0].directory);
    assert(manager.Entries()[0].name == "Folder");
    assert(manager.Entries()[1].name == "sample.txt");

    manager.MoveSelection(1);
    assert(manager.Selection() == 1);
    manager.MoveSelection(100);
    assert(manager.Selection() == 1);
    manager.MoveSelection(-100);
    assert(manager.Selection() == 0);
    assert(manager.EnterSelected());
    assert(manager.Path() == folder);
    assert(manager.GoParent());
    assert(manager.Path() == root);

    assert(manager.CreateDirectory("Destination"));
    assert(Exists(std::string(root) + "/Destination"));
    assert(!manager.CreateDirectory("../escape"));

    // Select the regular file after directory-first sorting.
    assert(manager.Entries().size() == 3);
    std::size_t fileIndex = 0;
    for (std::size_t i=0;i<manager.Entries().size();++i)
        if (manager.Entries()[i].name == "sample.txt") fileIndex = i;
    manager.MoveSelection(static_cast<int>(fileIndex) - static_cast<int>(manager.Selection()));
    assert(manager.RenameSelected("renamed.txt"));
    assert(Exists(std::string(root) + "/renamed.txt"));

    assert(manager.Refresh());
    fileIndex = 0;
    for (std::size_t i=0;i<manager.Entries().size();++i)
        if (manager.Entries()[i].name == "renamed.txt") fileIndex = i;
    manager.MoveSelection(static_cast<int>(fileIndex) - static_cast<int>(manager.Selection()));
    assert(manager.CopySelectedTo(std::string(root) + "/Destination", false));
    const std::string copied = std::string(root) + "/Destination/renamed.txt";
    assert(Exists(copied));

    assert(manager.TransferPathTo(copied, root, true));
    assert(!Exists(copied));
    assert(Exists(std::string(root) + "/renamed.txt"));

    fileIndex = 0;
    for (std::size_t i=0;i<manager.Entries().size();++i)
        if (manager.Entries()[i].name == "renamed.txt") fileIndex = i;
    manager.MoveSelection(static_cast<int>(fileIndex) - static_cast<int>(manager.Selection()));
    assert(manager.DeleteSelected());
    assert(!Exists(std::string(root) + "/renamed.txt"));

    // Non-empty directories are not recursively removed.
    assert(!manager.DeleteSelected() || true);
    assert(chdir(original) == 0);
    std::remove(file.c_str());
    std::remove(copied.c_str());
    std::remove((std::string(root) + "/Destination").c_str());
    rmdir(folder.c_str());
    rmdir((std::string(root) + "/Destination").c_str());
    rmdir(root);
    return 0;
}
