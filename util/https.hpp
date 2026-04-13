#pragma once

#include <iostream>
#include <boost/asio.hpp>
#include <boost/asio/ssl.hpp>
#include <boost/url.hpp>
#include "appstate.hpp"


//synchronously send a https get request and returns the full body + headers

inline std::string httpsGet(std::string path, std::string host = AppState::host){
    
    try{
    boost::asio::io_context context;
    boost::system::error_code ec;

    boost::urls::url url = boost::urls::url_view("https://" + host + path);

    boost::asio::ip::tcp::resolver resolver(context);

    std::string url_host = url.host();
    std::string url_path = url.path();


    auto endpoints = resolver.resolve(url_host, "443", ec);

    if(ec){
        std::cout << "Host could not be resolved.";
    }

    boost::asio::ssl::context ssl_context(boost::asio::ssl::context::tls_client);
    boost::asio::ssl::stream<boost::asio::ip::tcp::socket> socket(context,ssl_context);

    boost::asio::connect(socket.lowest_layer(), endpoints,ec);

    if(ec){
            std::cout << "Connection to " << host << " failed.\n";
    }
    
    SSL_set_tlsext_host_name(socket.native_handle(), url_host.c_str());
    socket.handshake(boost::asio::ssl::stream_base::client);

    std::string request =
    "GET " + url_path + " HTTP/1.1\r\n"
    "Host: " + url_host + "\r\n"
    "Connection: close\r\n\r\n";

    boost::asio::write(socket, boost::asio::buffer(request), ec);

    /*
    boost::asio::streambuf response;
    boost::asio::read_until(socket, response,"\r\n\r\n", ec);
    std::istream stream(&response);
    */

    //optional: read output headers seperately
    
    std::string fixed_buffer(256,' ');
    boost::asio::read(socket,boost::asio::buffer(fixed_buffer),ec);  

    std::string body = fixed_buffer;
    
    return body;
    }catch (std::exception e){
        return "error";
    }
}

//todo: function that asynchronously checks paths given a wordlist
inline std::string httpsGetList(std::string wordlist, std::string host = AppState::host){
    /*
    boost::asio::io_context context;
    boost::system::error_code ec;

    boost::urls::url url = boost::urls::url_view("https://" + host + path);

    boost::asio::ip::tcp::resolver resolver(context);

    std::string url_host = url.host();
    std::string url_path = url.path();


    auto endpoints = resolver.resolve(url_host, "443", ec);

    if(ec){
        std::cout << "Host could not be resolved.";
    }

    boost::asio::ssl::context ssl_context(boost::asio::ssl::context::tls_client);
    boost::asio::ssl::stream<boost::asio::ip::tcp::socket> socket(context,ssl_context);

    boost::asio::connect(socket.lowest_layer(), endpoints,ec);

    if(ec){
            std::cout << "Connection to " << host << " failed.\n";
    }
    
    SSL_set_tlsext_host_name(socket.native_handle(), url_host.c_str());
    socket.handshake(boost::asio::ssl::stream_base::client);

    std::string request =
    "GET " + url_path + " HTTP/1.1\r\n"
    "Host: " + url_host + "\r\n"
    "Connection: close\r\n\r\n";

    boost::asio::write(socket, boost::asio::buffer(request), ec);


    boost::asio::streambuf response;
    boost::asio::read_until(socket, response,"\r\n\r\n", ec);
    std::istream stream(&response);
    

    
    
    std::string fixed_buffer(256,' ');
    boost::asio::read(socket,boost::asio::buffer(fixed_buffer),ec);  
    
    std::string body = fixed_buffer;    
    
    return body;
    */

   return " ";
}



//todo: send a post request
inline std::string httpsPost(){
    std::string body = "";

    return body;
}