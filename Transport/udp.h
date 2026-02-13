#ifndef UDP_TRANSPORT_H
#define UDP_TRANSPORT_H

#include <asio.hpp>
#include <array>
#include <functional>
#include <string>
#include <atomic>
#include "transport.h"

class UdpTransport:
        public std::enable_shared_from_this<UdpTransport>,
        public ITransport
{
public:
    using ReceiveCallback =
        std::function<void(const uint8_t* data, std::size_t length)>;

    UdpTransport(asio::io_context& io,
                 const std::string& bind_ip,
                 uint16_t bind_port,
                 const std::string& remote_ip,
                 uint16_t remote_port);

    ~UdpTransport();

    void start();
    void stop();

    void async_send(const uint8_t* data, std::size_t length);

    void set_receive_callback(ReceiveCallback cb);

private:
    void start_receive();
    void handle_receive(const std::error_code& error,
                        std::size_t bytes_transferred);

private:
    asio::io_context& io_;
    asio::ip::udp::socket socket_;
    asio::ip::udp::endpoint local_endpoint_;
    asio::ip::udp::endpoint remote_endpoint_;
    asio::ip::udp::endpoint sender_endpoint_;

    std::array<uint8_t, 2048> recv_buffer_;

    ReceiveCallback receive_callback_;

    std::atomic<bool> running_;
};

#endif // UDP_TRANSPORT_H
