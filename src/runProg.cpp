#include "appstate.hpp"
#include <boost/asio.hpp>
#include <iostream>
#include <thread>
#include <runProg.hpp>

namespace asio = boost::asio;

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

void runProg(){
    if (AppState::checkPorts){
        checkPorts();
    }

    if(AppState::testXSS){
        //testing for xss vulnerabilities
    }

    if(AppState::forceDirectories){
        //discovering directories
    }
}