#include "Shell.hpp"
#include <iostream>
#include <sstream>
#include <string>

namespace {
const std::string p = "ali@linux-sim:~$ ";
int total = 0, failed = 0;

// Each case gets a fresh filesystem. Include the prompt before exit, but not after it.
void check(const std::string& label, const std::string& input,
           const std::string& output, const std::string& errors = "") {
    ++total;
    sim::Shell shell;
    std::istringstream in(input + "\nexit\n");
    std::ostringstream out, err;
    shell.run(in, out, err);
    if (out.str() == p + output + p && err.str() == errors) return;
    ++failed;
    std::cerr << "FAIL: " << label << "\nexpected stdout: [" << p + output + p
              << "]\nactual stdout: [" << out.str() << "]\nexpected stderr: ["
              << errors << "]\nactual stderr: [" << err.str() << "]\n";
}
}

int main() {
    check("pwd", "pwd", "/home/ali\n");
    check("pwd error", "pwd x", "", "pwd: too many arguments\n");
    check("root parent", "cd ../../..\npwd\ncd", "ali@linux-sim:/$ /\nali@linux-sim:/$ ");
    check("path through file", "cd lab/a.txt/..", "", "cd: lab/a.txt/..: Not a directory\n");
    check("missing intermediate", "cd missing/../lab", "", "cd: missing/../lab: No such file or directory\n");
    check("long ls", "ls -l Documents", "-     29 main.cpp\n-     21 notes.txt\n-     58 students.csv\n");
    check("hidden", "ls -a Desktop", ".\n..\n");
    check("ls atomic", "ls lab/a.txt missing", "", "ls: cannot access 'missing': No such file or directory\n");
    check("file atomic", "file lab/a.txt missing", "", "file: cannot open 'missing' (No such file or directory)\n");
    check("cpp trailing slash", "file Documents/main.cpp///", "Documents/main.cpp///: C++ source, ASCII text\n");
    check("h trailing slash", "mv Documents/main.cpp test.h\nfile test.h/", p + "test.h/: C++ source, ASCII text\n");
    check("empty before suffix", "file lab/main.cpp/", "lab/main.cpp/: empty\n");
    check("wildcard", "ls lab/name??.*", "lab/name01.txt\nlab/name02.py\nlab/nameab.py\n");
    check("negative class", "ls lab/[!a].txt", "lab/b.txt\n");
    check("dot pattern", "ls lab/.*", "lab/.hidden\n");
    check("unmatched", "ls *.xyz", "", "ls: cannot access '*.xyz': No such file or directory\n");
    check("move verbose", "mv -v lab/a.txt Desktop/", "renamed 'lab/a.txt' -> 'Desktop/a.txt'\n");
    check("move into self", "mv lab lab/src/z", "", "mv: cannot move 'lab' to a subdirectory of itself, 'lab/src/z'\n");
    check("move no overwrite", "mv -fn lab/a.txt lab/b.txt\nls lab/a.txt", p + "lab/a.txt\n");
    check("move partial", "mv lab/a.txt missing Desktop\nls Desktop", p + "a.txt\n", "mv: cannot stat 'missing': No such file or directory\n");
    check("nano cancel", "nano x\ntest\n:q\nfile x", p, "file: cannot open 'x' (No such file or directory)\n");
    check("nano append", "nano Documents/notes.txt\nabc\n:wq", "[nano] saved 'Documents/notes.txt' (25 bytes)\n");
    check("tree", "BigDashTree -d lab", "lab\n`-- src\n\n1 directory\n");
    check("history zero", "BigDashHistory 0", "");
    check("history large", "pwd\nBigDashHistory 100", "/home/ali\n" + p + "1  pwd\n2  BigDashHistory 100\n");
    check("history clear", "pwd\nBigDashHistory -c\nBigDashHistory", "/home/ali\n" + p + p + "1  BigDashHistory\n");
    check("invalid exit", "exit hello\npwd", p + "/home/ali\n", "exit: too many arguments\n");
    check("unknown", "foo", "", "bash: foo: command not found\n");
    std::cout << (total - failed) << '/' << total << " passed\n";
    return failed ? 1 : 0;
}
