#include <iostream> 
#include <filesystem> 
namespace fs = std::filesystem; 
 
void search(const std::string &pattern, const std::string &base=".") { 
    for (auto &p : fs::recursive_directory_iterator(base)) { 
        if (p.path().filename().string().find(pattern) != std::string::npos) 
            std::cout << p.path().string() << "\n"; 
    } 
}
int main() { 
    std::string cmd; 
    std::cout << "File Explorer (Day 4)\n"; 
    while (true) { 
        std::cout << fs::current_path() << " > "; 
        if (!std::getline(std::cin, cmd)) break; 
        if (cmd == "exit") break; 
        else if (cmd.rfind("search ",0)==0) { 
            std::string rest = cmd.substr(7); 
            auto pos = rest.find(' '); 
            if (pos == std::string::npos) search(rest, "."); 
            else search(rest.substr(0,pos), rest.substr(pos+1)); 
        } 
        else std::cout << "Use: search <pattern> [path]\n"; 
    } 
}
