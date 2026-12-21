#include "FileSystem.hpp"

namespace sim {

void FileSystem::seed() {
    for (const auto* path : {
        "/bin", "/etc", "/home", "/home/ali", "/home/ali/Desktop",
        "/home/ali/Documents", "/home/ali/Downloads", "/home/ali/Pictures",
        "/home/ali/lab", "/home/ali/lab/src", "/home/milad", "/home/milad/Downloads",
        "/home/reza", "/home/reza/Downloads", "/root", "/root/Downloads", "/tmp",
        "/usr", "/usr/bin", "/var", "/var/log"
    }) attach(locate(path), std::make_shared<Directory>());

    append(locate("/etc/passwd"), "root:x:0:0\nali:x:1000:1000\n");
    append(locate("/etc/hosts"), "127.0.0.1 localhost\n");
    append(locate("/etc/fstab"), "/dev/sda1 / ext4 defaults 0 1\n");
    append(locate("/home/ali/.bashrc"), "# bashrc\n");
    append(locate("/home/ali/Documents/notes.txt"), "line 1\nline 2\nline 3\n");
    append(locate("/home/ali/Documents/students.csv"),
           "Name,Age,City\nAli,20,Tehran\nSara,22,Shiraz\nAmir,19,Tabriz\n");
    append(locate("/home/ali/Documents/main.cpp"), "int main() {\n    return 0;\n}\n");
    for (const auto* name : {
        ".hidden", "Zed.txt", "a.txt", "ad12.py", "b.txt", "bg9x.py", "main.cpp",
        "name01.txt", "name02.py", "nameab.py", "notes.txt", "src/x.py"
    }) append(locate(std::string("/home/ali/lab/") + name), "");
}

} // namespace sim
