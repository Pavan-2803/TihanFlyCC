#ifndef LINK_H
#define LINK_H

#include <memory>
#include <functional>
#include <atomic>
#include <chrono>

#include "transport.h"
#include "mavlink_parser.h"
#include "asio.hpp"

class Link : public std::enable_shared_from_this<Link>
{
public:
    enum class Status {
        Disconnected,
        Connected,
        Timeout
    };

    using MessageCallback =
        std::function<void(const mavlink_message_t&, int link_id)>;

    Link(int id,
         std::shared_ptr<ITransport> transport,asio::io_context& io);

    void start();
    void stop();

    void send(const uint8_t* data, std::size_t length);

    Status status() const;
    int id() const;

    void set_message_callback(MessageCallback cb);

private:
    void handle_message(const mavlink_message_t& msg);
    void handle_raw_data(const uint8_t* data, std::size_t length);

private:
    int link_id_;

    std::shared_ptr<ITransport> transport_;
    MAVLinkParser parser_;

    std::atomic<Status> status_;
    asio::io_context& io_;

    MessageCallback message_callback_;

    std::chrono::steady_clock::time_point last_heartbeat_;
};

#endif
