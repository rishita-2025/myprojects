#include <iostream> 
#include <filesystem> 
#include <sys/stat.h> 
namespace fs = std::filesystem; 
 
std::string perms_to_string(fs::perms p){ 
    std::string s; 
    s += ((p & fs::perms::owner_read) != fs::perms::none) ? 'r' : '-'; 
    s += ((p & fs::perms::owner_write) != fs::perms::none) ? 'w' : '-'; 
    s += ((p & fs::perms::owner_exec) != fs::perms::none) ? 'x' : '-'; 
    s += ((p & fs::perms::group_read) != fs::perms::none) ? 'r' : '-'; 
    s += ((p & fs::perms::group_write) != fs::perms::none) ? 'w' : '-'; 
    s += ((p & fs::perms::group_exec) != fs::perms::none) ? 'x' : '-'; 
    s += ((p & fs::perms::others_read) != fs::perms::none) ? 'r' : '-'; 
    s += ((p & fs::perms::others_write) != fs::perms::none) ? 'w' : '-'; 
    s += ((p & fs::perms::others_exec) != fs::perms::none) ? 'x' : '-'; 
    return s; 
}
int main(){ 
    std::string cmd; 
    std::cout << "File Explorer (Day 5)\n"; 
    while (true) { 
        std::cout << fs::current_path() << " > "; 
        if(!std::getline(std::cin, cmd)) break; 
        if (cmd == "exit") break; 
        else if (cmd.rfind("stat ",0)==0) { 
            std::string path = cmd.substr(5); 
            try { 
                auto st = fs::status(path); 
                std::cout << path << "\n"; 
                std::cout << "  perms: " << perms_to_string(st.permissions()) << "\n"; 
                if (fs::exists(path) && !fs::is_directory(path)) 
                    std::cout << "  size: " << (long long)fs::file_size(path) << "\n"; 
            } catch (std::exception &e) { std::cerr << "stat error: " << e.what() << "\n"; } 
        } 
        else if (cmd.rfind("chmod ",0)==0) { 
            std::string rest = cmd.substr(6); 
            auto pos = rest.find(' '); 
            if (pos == std::string::npos) { std::cout << "chmod <octal> <path>\n"; continue; } 
            std::string oct = rest.substr(0,pos), path = rest.substr(pos+1); 
            int mode = 0; 
            try { mode = std::stoi(oct, nullptr, 8); } catch (...) { std::cout<<"Invalid octal\n"; 
continue; } 
            if (chmod(path.c_str(), mode) != 0) perror("chmod"); 
            else std::cout << "Permissions changed\n"; 
        } 
        else std::cout << "Use: stat <path>  or  chmod <octal> <path>\n"; 
    } 
    return 0; 
}
