#include <iostream>
#include <boost/asio.hpp>

namespace asio = boost::asio;

class AppState{
public:
    static asio::ip::address IP;

    static bool checkPorts;
    static bool testXSS;
    static bool forceDirectories;

    static asio::io_context context;
};