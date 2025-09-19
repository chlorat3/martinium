#include <iostream>
#include <vector>
#include <string>
#include <boost/asio.hpp>
#include "var_int.hpp"

using boost::asio::ip::tcp;

std::vector<uint8_t> makeStringPayload(const std::string &s) {
    std::vector<uint8_t> out;
    auto len = VarInt::encode((int)s.size());
    out.insert(out.end(), len.begin(), len.end());
    out.insert(out.end(), s.begin(), s.end());
    return out;
}

void sendPacket(tcp::socket &sock, int packetId, const std::vector<uint8_t> &payload) {
    std::vector<uint8_t> data;
    auto id = VarInt::encode(packetId);
    data.insert(data.end(), id.begin(), id.end());
    data.insert(data.end(), payload.begin(), payload.end());

    auto totalLen = VarInt::encode((int)data.size());
    std::vector<uint8_t> packet;
    packet.insert(packet.end(), totalLen.begin(), totalLen.end());
    packet.insert(packet.end(), data.begin(), data.end());

    boost::asio::write(sock, boost::asio::buffer(packet));
}

int main() {
    try {
        boost::asio::io_context io;
        tcp::acceptor acceptor(io, tcp::endpoint(tcp::v4(), 25565));
        std::cout << "mc-status server (avec VarInt class) en écoute sur :25565\n";

        for (;;) {
            tcp::socket sock(io);
            acceptor.accept(sock);

            std::cout << "Client connecté\n";

            int packetLen = VarInt::readFromSocket(sock);
            std::vector<uint8_t> packet(packetLen);
            boost::asio::read(sock, boost::asio::buffer(packet.data(), packetLen));

            size_t idx = 0;
            int packetId = VarInt::decode(packet, idx);
            if (packetId != 0x00) { sock.close(); continue; }

            int protocol = VarInt::decode(packet, idx);
            int hostLen = VarInt::decode(packet, idx);
            idx += hostLen; 
            idx += 2; 
            int nextState = VarInt::decode(packet, idx);

            if (nextState != 1) { sock.close(); continue; }

            int len2 = VarInt::readFromSocket(sock);
            std::vector<uint8_t> p2(len2);
            boost::asio::read(sock, boost::asio::buffer(p2.data(), len2));
            size_t idx2 = 0;
            int id2 = VarInt::decode(p2, idx2);

            if (id2 == 0x00) {
                std::string json = R"({"version":{"name":"Hello World","protocol":-1},"players":{"max":20,"online":0},"description":{"text":"Hello world"}})";
                auto payload = makeStringPayload(json);
                sendPacket(sock, 0x00, payload);

                int len3 = VarInt::readFromSocket(sock);
                std::vector<uint8_t> p3(len3);
                boost::asio::read(sock, boost::asio::buffer(p3.data(), len3));
                size_t idx3 = 0;
                int id3 = VarInt::decode(p3, idx3);
                if (id3 == 0x01) {
                    std::vector<uint8_t> pong(p3.begin() + idx3, p3.end());
                    sendPacket(sock, 0x01, pong);
                }
            }
            sock.close();
        }
    } catch (std::exception &e) {
        std::cerr << "Erreur: " << e.what() << "\n";
    }
    return 0;
}

