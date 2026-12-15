#include "../local_file_manager.h"

#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <unistd.h>
#include <sys/stat.h>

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
    std::fputs("test", fp);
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

    assert(chdir(original) == 0);
    std::remove(file.c_str());
    rmdir(folder.c_str());
    rmdir(root);
    return 0;
}
