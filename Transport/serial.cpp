#include "serial.h"
#include <iostream>

SerialTransport::SerialTransport(asio::io_context& io,
                                 const std::string& port_name,
                                 uint32_t baud_rate)
    : io_(io),
      serial_(io),
      port_name_(port_name),
      baud_rate_(baud_rate),
      running_(false)
{
}

SerialTransport::~SerialTransport()
{
    stop();
}

void SerialTransport::start()
{
    if (running_)
        return;

    std::error_code ec;

    serial_.open(port_name_, ec);
    if (ec) {
        std::cerr << "Serial open error: "
                  << ec.message() << std::endl;
        return;
    }

    // Configure serial port
    serial_.set_option(asio::serial_port_base::baud_rate(baud_rate_));
    serial_.set_option(asio::serial_port_base::character_size(8));
    serial_.set_option(asio::serial_port_base::parity(
        asio::serial_port_base::parity::none));
    serial_.set_option(asio::serial_port_base::stop_bits(
        asio::serial_port_base::stop_bits::one));
    serial_.set_option(asio::serial_port_base::flow_control(
        asio::serial_port_base::flow_control::none));

    running_ = true;

    start_receive();

    //Replace with logger
    std::cout << "[Serial] Started on "
              << port_name_
              << " @ " << baud_rate_
              << std::endl;
}

void SerialTransport::stop()
{
    if (!running_)
        return;

    running_ = false;

    std::error_code ec;
    serial_.cancel(ec);
    serial_.close(ec);

    if (ec) {
        std::cerr << "Serial close error: "
                  << ec.message() << std::endl;
    }

    //Replace with logger
    std::cout << "[Serial] Stopped" << std::endl;
}

void SerialTransport::set_receive_callback(ReceiveCallback cb)
{
    receive_callback_ = std::move(cb);
}

void SerialTransport::start_receive()
{
    if (!running_)
        return;

        auto self = shared_from_this();

    serial_.async_read_some(
        asio::buffer(recv_buffer_),

        [self](std::error_code ec, std::size_t bytes_transferred)
        {
            self->handle_receive(ec, bytes_transferred);
        });
}

void SerialTransport::handle_receive(const std::error_code& error,
                                     std::size_t bytes_transferred)
{
    if (!running_)
        return;

    if (!error && bytes_transferred > 0)
    {
        if (receive_callback_)
        {
            receive_callback_(recv_buffer_.data(),
                              bytes_transferred);
        }
    }
    else if (error)
    {
        //Replace with logger
        std::cerr << "Serial receive error: "
                  << error.message() << std::endl;
    }

    start_receive(); // Continue listening
}

void SerialTransport::async_send(const uint8_t* data,
                                 std::size_t length)
{
    if (!running_)
        return;
    auto self = shared_from_this();
    auto buffer = std::make_shared<std::vector<uint8_t>>(data, data + length);

    asio::async_write(
        serial_,    
        asio::buffer(*buffer),
        [self,buffer](std::error_code ec, std::size_t /*bytes_written*/)
        {
            if (ec)
            {
                //Replace with logger
                std::cerr << "Serial send error: "
                          << ec.message() << std::endl;
            }
        });
}
