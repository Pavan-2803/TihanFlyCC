#pragma once

#include <memory>
#include <unordered_map>
#include <mutex>
#include <vector>
#include <asio.hpp>
#include <mavlink/ardupilotmega/mavlink.h>

#include "link.h"
#include "transport.h"

#include <chrono>

struct LinkHealth
{
    std::chrono::steady_clock::time_point last_heartbeat;
};


class LinkManager
{
public:

    using MessageCallback =
        std::function<void(const mavlink_message_t&, int)>;

    LinkManager();

    int add_link(std::shared_ptr<ITransport> transport,
                 asio::io_context& io);

    void remove_link(int link_id);

    void start_link(int link_id);
    void stop_link(int link_id);

    void start_all();
    void stop_all();

    void send(int link_id,
              const uint8_t* data,
              std::size_t length);

    void broadcast(const uint8_t* data,
                   std::size_t length);

    void set_message_callback(MessageCallback cb);
   // void monitor_links();

private:

    std::shared_ptr<Link> get_link(int link_id);

private:

    std::unordered_map<int, std::shared_ptr<Link>> links_;
    std::unordered_map<int, LinkHealth> link_health_;
    std::chrono::seconds heartbeat_timeout_{5};


    std::mutex mutex_;

    int next_id_;

    MessageCallback message_callback_;
};