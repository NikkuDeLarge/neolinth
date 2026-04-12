#include <iostream>
#include <boost/asio.hpp>
#include "appstate.hpp"
#include "resolve.hpp"
#include "runProg.hpp"
#include "main.hpp"

namespace asio = boost::asio;

bool AppState::checkPorts = false;
bool AppState::testXSS = false;
bool AppState::forceDirectories = false;
asio::ip::address AppState::IP;
asio::io_context AppState::context;

void help(){
    std::cout  << "-host + [hostname] for setting the host\n" << "-ip + [ipaddress] for setting an ip\n" << 
                "-cP to enable port scanning\n" << "-xss for cross-site-scripting checks\n" <<
                "-h for help\n";
}

int main(int argc, char* argv[]) {

    std::string argument;
    try{
        for (int i = 1; i < argc; i++){
            argument = argv[i];

            if(argument == "-host"){       
                try{
                    AppState::IP = resolveHost(argv[i+1]);
                    i++;
                }catch(std::exception& e){
                    std::cout << "Invalid arguments. Try again. Use -h for help.\n";
                    return 1;
                }         
                
            }else if(argument == "-ip"){
                try{
                    AppState::IP = resolveIP(argv[i+1]);
                    i++;
                }catch(std::exception& e){
                    std::cout << "Invalid arguments. Try again. Use -h for help.\n";
                    return 1;
                }
                
            }
            else if (argument == "-cP"){
                AppState::checkPorts = true;
            }else if(argument == "-xss"){
                AppState::testXSS = true;
            }else if(argument == "-h"){
                help();
                return 0;
            }else{
                std::cout << "Invalid arguments. Try again. Use -h for help.\n";
                return 1;
            }
        }
    
    }catch(std::exception& e){
        std::cout << "Something went wrong. Try again.\n";
        return 1;
    }

    if (argc > 1){
        std::cout << "running program\n";
    runProg();
    }else{
        std::cout << "No flags specified.\n";
    }
    

    return 0;
}
