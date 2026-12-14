#define ASIO_STANDALONE
#include <asio.hpp>
#include <iostream>
#include <string>

using asio::ip::tcp;

int main() {
    try {
        asio::io_context io;

        // 1. Open port 8080 and wait for someone to connect
        tcp::acceptor acceptor(io, tcp::endpoint(tcp::v4(), 8080));
        std::cout << "Waiting for a client to connect on port 8080...\n";

        tcp::socket socket(io);
        acceptor.accept(socket); // Program pauses here until a client connects
        std::cout << "Client connected!\n\n";

        while (true) {
            // 2. Wait for the client to send a message ending with '\n'
            asio::streambuf buffer;
            asio::read_until(socket, buffer, '\n');

            // Convert the raw bytes from the buffer into a normal std::string
            std::istream input_stream(&buffer);
            std::string received_msg;
            std::getline(input_stream, received_msg);
            std::cout << "Client: " << received_msg << "\n";

            // 3. Type a reply and send it back with a '\n' at the end
            std::cout << "You: ";
            std::string reply;
            std::getline(std::cin, reply);
            reply += "\n"; // Crucial: tells the client where the message ends
            asio::write(socket, asio::buffer(reply));
        }
    } catch (std::exception& e) {
        std::cout << "Connection closed: " << e.what() << "\n";
    }
    return 0;
}
