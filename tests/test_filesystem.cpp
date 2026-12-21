#include <iostream>
#include <cassert>
#include "FileSystem.hpp"

using namespace sim;

int main()
{
    FileSystem fs;

    // Test 1: Initial directory
    assert(fs.pwd() == "/home/ali");
    std::cout << "[PASS] Initial directory\n";

    // Test 2: Absolute path
    fs.cd("/etc");
    assert(fs.pwd() == "/etc");
    std::cout << "[PASS] Absolute path\n";

    // Test 3: Parent directory
    fs.cd("..");
    assert(fs.pwd() == "/");
    std::cout << "[PASS] Parent directory\n";

    // Test 4: Relative path
    fs.cd("home/ali/Documents");
    assert(fs.pwd() == "/home/ali/Documents");
    std::cout << "[PASS] Relative path\n";

    // Test 5: Existing file
    auto file = fs.resolve("notes.txt");
    assert(!file->isDirectory());
    std::cout << "[PASS] File detection\n";

    // Test 6: Directory detection
    auto dir = fs.resolve("/home/ali");
    assert(dir->isDirectory());
    std::cout << "[PASS] Directory detection\n";

    // Test 7: Create virtual file
    fs.append(fs.locate("test.txt"), "Hello");

    auto newFile = std::dynamic_pointer_cast<File>(
        fs.resolve("test.txt"));

    assert(newFile && newFile->text() == "Hello");
    std::cout << "[PASS] Virtual file creation\n";

    // Test 8: Append content
    fs.append(fs.locate("test.txt"), " World");
    assert(newFile->text() == "Hello World");
    std::cout << "[PASS] Append content\n";

    // Test 9: Move file
    fs.relocate(
        fs.locate("test.txt"),
        fs.locate("/tmp/test.txt"));

    assert(fs.resolve("/tmp/test.txt") == newFile);
    assert(!fs.locate("test.txt").node());
    std::cout << "[PASS] Move file\n";

    // Test 10: Invalid path
    bool errorCaught = false;

    try
    {
        fs.cd("/invalid_directory");
    }
    catch (const std::exception &)
    {
        errorCaught = true;
    }

    assert(errorCaught);
    assert(fs.pwd() == "/home/ali/Documents");
    std::cout << "[PASS] Invalid path handling\n";

    std::cout << "\nAll tests passed successfully!\n";

    return 0;
}
