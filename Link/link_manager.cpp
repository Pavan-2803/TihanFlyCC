#include "link_manager.h"

LinkManager::LinkManager()
    : next_id_(1)
{
}

int LinkManager::add_link(std::unique_ptr<ITransport> transport)
{
    std::lock_guard<std::mutex> lock(mutex_);

    int id = next_id_++;

    auto link = std::make_unique<Link>(id, std::move(transport));

    link->set_message_callback(
        [this](const mavlink_message_t& msg, int link_id)
        {
            if (message_callback_)
                message_callback_(msg, link_id);
        });

    links_[id] = std::move(link);

    return id;
}

void LinkManager::remove_link(int link_id)
{
    std::lock_guard<std::mutex> lock(mutex_);
    links_.erase(link_id);
}

void LinkManager::start_link(int link_id)
{
    std::lock_guard<std::mutex> lock(mutex_);
    links_[link_id]->start();
}

void LinkManager::stop_link(int link_id)
{
    std::lock_guard<std::mutex> lock(mutex_);
    links_[link_id]->stop();
}

void LinkManager::set_message_callback(MessageCallback cb)
{
    message_callback_ = std::move(cb);
}
