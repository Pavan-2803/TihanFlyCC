#ifndef LINK_MANAGER_H
#define LINK_MANAGER_H

#include <unordered_map>
#include <memory>
#include <mutex>
#include "link.h"

class LinkManager
{
public:
    using MessageCallback =
        std::function<void(const mavlink_message_t&, int link_id)>;

    LinkManager();

    int add_link(std::unique_ptr<ITransport> transport);
    void remove_link(int link_id);

    void start_link(int link_id);
    void stop_link(int link_id);

    void set_message_callback(MessageCallback cb);

private:
    std::unordered_map<int, std::unique_ptr<Link>> links_;
    std::mutex mutex_;
    int next_id_;

    MessageCallback message_callback_;
};

#endif
