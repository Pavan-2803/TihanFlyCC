#include "udp.h"
#include <iostream>

UdpTransport::UdpTransport(asio::io_context& io,
                           const std::string& bind_ip,
                           uint16_t bind_port,
                           const std::string& remote_ip,
                           uint16_t remote_port)
    : io_(io),
      socket_(io),
      local_endpoint_(asio::ip::make_address(bind_ip), bind_port),
      remote_endpoint_(asio::ip::make_address(remote_ip), remote_port),
      running_(false)
{
}

UdpTransport::~UdpTransport()
{
    stop();
}

void UdpTransport::start()
{
    if (running_)
        return;

    std::error_code ec;

    socket_.open(asio::ip::udp::v4(), ec);
    if (ec) {
        std::cerr << "UDP open error: " << ec.message() << std::endl;
        return;
    }

    socket_.bind(local_endpoint_, ec);
    if (ec) {
        std::cerr << "UDP bind error: " << ec.message() << std::endl;
        return;
    }

    running_ = true;

    start_receive();

    std::cout << "[UDP] Started on "
              << local_endpoint_.address().to_string()
              << ":" << local_endpoint_.port()
              << std::endl;
}

void UdpTransport::stop()
{
    if (!running_)
        return;

    running_ = false;

    std::error_code ec;
    socket_.close(ec);

    if (ec) {
        std::cerr << "UDP close error: " << ec.message() << std::endl;
    }

    std::cout << "[UDP] Stopped" << std::endl;
}

void UdpTransport::set_receive_callback(ReceiveCallback cb)
{
    receive_callback_ = std::move(cb);
}

void UdpTransport::start_receive()
{
    if (!running_)
        return;

    auto self = shared_from_this();
    socket_.async_receive_from(
        asio::buffer(recv_buffer_),
        sender_endpoint_,
        [self](std::error_code ec, std::size_t bytes_transferred)
        {
            self->handle_receive(ec, bytes_transferred);
        });
}

void UdpTransport::handle_receive(const std::error_code& error,
                                  std::size_t bytes_transferred)
{
    if (!running_)
        return;

    if (!error && bytes_transferred > 0)
    {
        if (receive_callback_)
        {
            receive_callback_(recv_buffer_.data(), bytes_transferred);
        }
    }
    else if (error)
    {
        std::cerr << "UDP receive error: "
                  << error.message() << std::endl;
    }

    start_receive(); // Continue listening
}

void UdpTransport::async_send(const uint8_t* data,
                              std::size_t length)
{
    if (!running_)
        return;

    auto self = shared_from_this();

    auto buffer =
        std::make_shared<std::vector<uint8_t>>(data, data + length);

    // Choose endpoint:
    // If we already received something, reply to sender.
    // Otherwise use configured remote endpoint.
    asio::ip::udp::endpoint target_endpoint;

    if (sender_endpoint_.port() != 0)
    {
        target_endpoint = sender_endpoint_;
    }
    else
    {
        target_endpoint = remote_endpoint_;
    }

    socket_.async_send_to(
        asio::buffer(*buffer),
        target_endpoint,
        [self, buffer](std::error_code ec, std::size_t /*bytes_sent*/)
        {
            if (ec)
            {
                std::cerr << "UDP send error: "
                          << ec.message() << std::endl;
            }
        });
}

