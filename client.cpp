#include <asio.hpp>
#include <iostream>
#include <string>

int main() {
    asio::io_context io;
    asio::ip::tcp::socket socket(io);
    asio::ip::tcp::endpoint server_ep(asio::ip::make_address("127.0.0.1"), 8080);
    socket.connect(server_ep);
    std::cout << "You: ";
    std::string msg;
    std::getline(std::cin, msg);
    msg += '\n';
    asio::write(socket, asio::buffer(msg));
}
