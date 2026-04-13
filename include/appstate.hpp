#pragma once

#include <iostream>
#include <boost/asio.hpp>

namespace asio = boost::asio;

class AppState{
public:
    static asio::ip::address IP;

    static std::string host;

    static std::string wordlist_path;

    static bool checkPorts;
    static bool testXSS;
    static bool discoverDirectories;

    static asio::io_context context;
};