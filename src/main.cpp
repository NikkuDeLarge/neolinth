#include <iostream>
#include <boost/asio.hpp>
#include "appstate.hpp"
#include "resolve.hpp"
#include "runProg.hpp"
#include "main.hpp"

namespace asio = boost::asio;

bool AppState::checkPorts = false;
bool AppState::testXSS = false;
bool AppState::discoverDirectories = false;
std::string AppState::host;
asio::ip::address AppState::IP;
asio::io_context AppState::context;
std::string AppState::wordlist_path;

void help(){
    std::cout  << "-host + [hostname] for setting the host\n" << 
                "-ip + [ipaddress] for setting an ip\n" << 
                "-cP to enable port scanning\n" << 
                "-xss for cross-site-scripting checks\n" <<
                "-d + path to wordlist for discovering directories\n" <<
                "-h for help\n";
}

int main(int argc, char* argv[]) {

    std::string argument;
    try{
        for (int i = 1; i < argc; i++){
            argument = argv[i];

            if(argument == "-host"){       
                if(argc >= i + 1){
                    AppState::host = argv[i+1];
                    AppState::IP = resolveHost(argv[i+1]);
                    i++;
                }     
                
            }else if(argument == "-ip"){
                if(argc >= i + 1){
                    AppState::IP = resolveIP(argv[i+1]);
                    i++;
                }
                
            }else if(argument == "-h"){
                help();
                return 0;
            }else if (argument == "-cP"){
                AppState::checkPorts = true;
            }else if (argument == "-xss"){
                AppState::testXSS = true;
            }else if (argument == "-d"){

                if(argc >= i + 1){
                    AppState::wordlist_path = argv[i+1];
                    AppState::discoverDirectories = true;
                    i++;
                }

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
