#include "link_manager.h"

LinkManager::LinkManager()
    : next_id_(1)
{
}

int LinkManager::add_link(std::shared_ptr<ITransport> transport,
                          asio::io_context& io)
{
    std::lock_guard<std::mutex> lock(mutex_);

    int id = next_id_++;

    // Create shared Link
    auto link = std::make_shared<Link>(id, transport, io);

    // Forward message callback upward
    link->set_message_callback(
        [this](const mavlink_message_t& msg, int link_id)
        {
            if (message_callback_)
                message_callback_(msg, link_id);
        });

    links_[id] = link;

    return id;
}

void LinkManager::remove_link(int link_id)
{
    std::lock_guard<std::mutex> lock(mutex_);

    auto it = links_.find(link_id);
    if (it != links_.end())
    {
        it->second->stop();
        links_.erase(it);
    }
}

void LinkManager::start_link(int link_id)
{
    std::lock_guard<std::mutex> lock(mutex_);

    auto it = links_.find(link_id);
    if (it != links_.end())
        it->second->start();
}

void LinkManager::stop_link(int link_id)
{
    std::lock_guard<std::mutex> lock(mutex_);

    auto it = links_.find(link_id);
    if (it != links_.end())
        it->second->stop();
}

void LinkManager::set_message_callback(MessageCallback cb)
{
    message_callback_ = std::move(cb);
}

void LinkManager::send(int link_id, const uint8_t* data, std::size_t length)
{
    std::lock_guard<std::mutex> lock(mutex_);

    auto it = links_.find(link_id);
    if (it != links_.end())
        it->second->send(data, length);
}
