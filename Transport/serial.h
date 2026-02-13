#ifndef SERIAL_TRANSPORT_H
#define SERIAL_TRANSPORT_H

#include <asio.hpp>
#include <array>
#include <functional>
#include <string>
#include <atomic>
#include "transport.h"

class SerialTransport:
    public ITransport,
    public std::enable_shared_from_this<SerialTransport>
{
public:
    using ReceiveCallback =
        std::function<void(const uint8_t* data, std::size_t length)>;

    SerialTransport(asio::io_context& io,
                    const std::string& port_name,
                    uint32_t baud_rate);

    ~SerialTransport();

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
    asio::serial_port serial_;

    std::string port_name_;
    uint32_t baud_rate_;

    std::array<uint8_t, 2048> recv_buffer_;

    ReceiveCallback receive_callback_;

    std::atomic<bool> running_;
};

#endif // SERIAL_TRANSPORT_H
