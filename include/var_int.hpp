#pragma once
#include <string>

#include <cstdint>
#include <vector>
#include <stdexcept>
#include <boost/asio.hpp>

class var_int{
public:
    static std::vector<uint8_t> encode(int32_t value) {
        std::vector<uint8_t> out;
        do {
            uint8_t temp = value & 0x7F;
            value >>= 7;
            if (value != 0) temp |= 0x80;
            out.push_back(temp);
        } while (value != 0);
        return out;
    }

    static int32_t decode(const std::vector<uint8_t> &buf, size_t &idx) {
        int32_t numRead = 0, result = 0;
        uint8_t read;
        do {
            if (idx >= buf.size()) throw std::runtime_error("VarInt buffer overflow");
            read = buf[idx++];
            int32_t value = (read & 0x7F);
            result |= (value << (7 * numRead));
            numRead++;
            if (numRead > 5) throw std::runtime_error("VarInt too big");
        } while (read & 0x80);
        return result;
    }

    static int32_t readFromSocket(boost::asio::ip::tcp::socket &sock) {
        int32_t numRead = 0, result = 0;
        uint8_t read;
        for (;;) {
            boost::asio::read(sock, boost::asio::buffer(&read, 1));
            int32_t value = (read & 0x7F);
            result |= (value << (7 * numRead));
            numRead++;
            if ((read & 0x80) == 0) break;
            if (numRead > 5) throw std::runtime_error("VarInt too big from socket");
        }
        return result;
    }
private:
    usigned int var_int;
};

