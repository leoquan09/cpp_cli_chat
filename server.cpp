#include <asio.hpp>
#include <iostream>
#include <string>

int main() {
    asio::io_context io;
    asio::ip::tcp::acceptor acceptor(io, asio::ip::tcp::endpoint(asio::ip::tcp::v4(), 8080));
    asio::ip::tcp::socket client_socket(io);
    std::cout << "waiting for socket connection" << '\n';
    acceptor.accept(client_socket);
    std::cout << "client connected!" << '\n';
    // read first message
    asio::streambuf inbox;
    asio::read_until(client_socket, inbox, '\n');
    std::istream stream(&inbox);
    std::string msg;
    std::getline(stream, msg);
    std::cout << msg << '\n';
    // return message
    std::cout << "Reply to client";
    std::string reply;
    std::getline(std::cin, reply);
    reply += '\n';
    asio::write(client_socket, asio::buffer(reply));
}
