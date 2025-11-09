#include <iostream> 
#include <filesystem> 
#include <fstream> 
#include <unistd.h> 
namespace fs = std::filesystem; 
int main() { 
    std::string cmd; 
    std::cout << "File Explorer (Day 3)\n"; 
    while (true) { 
        std::cout << fs::current_path() << " > "; 
        if(!std::getline(std::cin, cmd)) break; 
        if (cmd == "exit") break; 
        else if (cmd == "ls") { 
            for (auto &p : fs::directory_iterator(fs::current_path())) 
                std::cout << p.path().filename().string() << "\n"; 
        } 
else if (cmd.rfind("create ",0)==0) { 
            std::string name = cmd.substr(7); 
            std::ofstream ofs(name); // create empty file 
            std::cout << "File created: " << name << "\n"; 
        } 
else if (cmd.rfind("delete ",0)==0) {
            std::string name = cmd.substr(7);
            fs::remove_all(name);
            std::cout << "Deleted: " << name << "\n";
        }
else if (cmd.rfind("copy ",0)==0) { 
            std::string rest = cmd.substr(5); 
            auto pos = rest.find(' '); 
            if (pos == std::string::npos) { std::cout<<"copy src dst\n"; continue; } 
            std::string src = rest.substr(0,pos), dst = rest.substr(pos+1); 
            try { fs::copy(src, dst, fs::copy_options::recursive | 
fs::copy_options::overwrite_existing); std::cout<<"Copied\n"; } 
            catch(std::exception &e) { std::cerr<<"copy error: "<<e.what()<<"\n"; } 
        }
else if (cmd.rfind("move ",0)==0) { 
            std::string rest = cmd.substr(5); 
            auto pos = rest.find(' '); 
            if (pos == std::string::npos) { std::cout<<"move src dst\n"; continue; } 
            std::string src = rest.substr(0,pos), dst = rest.substr(pos+1); 
            try { fs::rename(src,dst); std::cout<<"Moved\n"; } 
            catch(std::exception &e) { std::cerr<<"move error: "<<e.what()<<"\n"; } 
        } 
        else std::cout << "Unknown\n"; 
    }
return 0;
}
