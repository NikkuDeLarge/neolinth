#include <iostream>
#include <boost/asio.hpp>

namespace asio = boost::asio;

asio::ip::address resolveHost(const std::string& hostname) {
    asio::io_context io;

    asio::ip::tcp::resolver resolver(io);
    boost::system::error_code ec;

    // Resolve the hostname; empty string as service means "any port"
    auto results = resolver.resolve(hostname, "", ec);

    if (ec) {
        std::cerr << "Failed to resolve hostname: " << ec.message() << "\n";
        throw std::runtime_error("Hostname resolution failed");
    }

    // Pick the first resolved IP (IPv4 or IPv6)
    return results.begin()->endpoint().address();
}

asio::ip::address resolveIP(const std::string& IP_string){
    boost::system::error_code ec;
    auto address = asio::ip::make_address(IP_string,ec);

    if(ec){
        std::cerr << "Invalid IP.\n";
        throw std::runtime_error("IP could not be formed\n");
    }

    return address;
}



