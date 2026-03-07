#pragma once

#include <memory>
#include <functional>
#include <asio.hpp>
#include <mavlink/ardupilotmega/mavlink.h>

#include "transport.h"
#include "mavlink_parser.h"

class Link : public std::enable_shared_from_this<Link>
{
public:

    enum class Status
    {
        Disconnected,
        Connected
    };

    using MessageCallback =
        std::function<void(const mavlink_message_t&, int)>;

    Link(int id,
         std::shared_ptr<ITransport> transport,
         asio::io_context& io);

    void start();
    void stop();

    void send(const uint8_t* data,
              std::size_t length);

    void set_message_callback(MessageCallback cb);

    Status status() const;
    int id() const;

private:

    void handle_raw_data(const uint8_t* data,
                         std::size_t length);

    void handle_message(const mavlink_message_t& msg);

private:

    int link_id_;

    std::shared_ptr<ITransport> transport_;

    asio::io_context& io_;
    asio::strand<asio::io_context::executor_type> strand_;

    MAVLinkParser parser_;

    MessageCallback message_callback_;

    Status status_;
};