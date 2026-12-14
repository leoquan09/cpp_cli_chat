#include <asio.hpp>
#include <iostream>
#include <string>

int main() {
    // init
    asio::io_context io;
    asio::ip::tcp::socket socket(io);
    asio::ip::tcp::endpoint server_ep(asio::ip::make_address("127.0.0.1"), 8080);
    // connect to endpoint
    socket.connect(server_ep);
    // send message to server
    std::cout << "You: ";
    std::string msg;
    std::getline(std::cin, msg);
    msg += '\n';
    asio::write(socket, asio::buffer(msg));
    // read reply from server
    asio::streambuf incoming;
    asio::read_until(socket, incoming, '\n');
    std::istream stream(&incoming);
    std::string reply;
    std::getline(stream, reply);
    std::cout << "Server replied with: " << reply << '\n'; 
}
