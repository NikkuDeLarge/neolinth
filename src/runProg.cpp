#include "appstate.hpp"
#include <boost/asio.hpp>
#include <iostream>
#include <thread>
#include <runProg.hpp>
#include "https.hpp"
#include <fstream>

namespace asio = boost::asio;

std::string get_first_line(const std::string& input) {
    size_t pos = input.find('\n');

    if (pos == std::string::npos)
        return input;

    std::string line = input.substr(0, pos);

    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }

    return line;
}

void grabBanner(){

}

//checks opening status of all ports of ip in appstate asynchronously
void checkPorts(){
    boost::system::error_code ec;
        if(ec){
            std::cout << "Invalid IP. Try again.\n";
            return;
        }

        for (int i = 1; i <= PORTS; i++) {
            auto socket = std::make_shared<asio::ip::tcp::socket>(AppState::context);
            asio::ip::tcp::endpoint endpoint(AppState::IP, i);

            auto timer = std::make_shared<asio::steady_timer>(AppState::context);
            timer->expires_after(std::chrono::milliseconds(TIMEOUT_MS));

            socket->async_connect(endpoint,
                [socket, timer, i](const boost::system::error_code& ec) {
                    timer->cancel();
                    if (!ec) {
                        std::cout << "Port " << i << " open\n";
                    }
                });

            timer->async_wait([socket](const boost::system::error_code& ec) {
                if (!ec) {
                    
                    socket->close();
                }
            });
        }      

        AppState::context.run();
}

void discoverDirectories(){
    std::ifstream file(AppState::wordlist_path);

    if (!file.is_open()) {
        std::cerr << "Failed to open file\n";
        return;
    }

    std::string word;
    std::string response;

    while (std::getline(file, word)) {       
        
        response = get_first_line(httpsGet("/" + word, AppState::host));
        
        if (response == "error"){
            continue;
        }else if (std::stoi(response.substr(9,3)) < 400) {
            std::cout << "Path /" << word << " exists.\n";
        }
        
    }
}

void runProg(){

    //checking, if ports are open
    if (AppState::checkPorts){
        checkPorts();
    }

    //testing for xss vulnerabilities
    if(AppState::testXSS){
    }

    //discovering directories
    if(AppState::discoverDirectories){        
        discoverDirectories();
    }
}