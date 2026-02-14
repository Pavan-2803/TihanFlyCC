#ifndef LINK_MANAGER_H
#define LINK_MANAGER_H

#include <unordered_map>
#include <memory>
#include <mutex>
#include "link.h"
#include "asio.hpp"

class LinkManager
{
public:
    using MessageCallback =
        std::function<void(const mavlink_message_t&, int link_id)>;

    LinkManager();

    int add_link(std::shared_ptr<ITransport> transport, asio::io_context& io);
    void remove_link(int link_id);

    void start_link(int link_id);
    void stop_link(int link_id);
    void send(int link_id, const uint8_t* data, std::size_t length);
    void set_message_callback(MessageCallback cb);

private:
    std::unordered_map<int, std::shared_ptr<Link>> links_;
    std::mutex mutex_;
    int next_id_;

    MessageCallback message_callback_;
};

#endif
