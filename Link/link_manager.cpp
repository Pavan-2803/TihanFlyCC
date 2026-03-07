#include "link_manager.h"

LinkManager::LinkManager()
    : next_id_(1)
{
}

int LinkManager::add_link(std::shared_ptr<ITransport> transport,
                          asio::io_context& io)
{
    std::shared_ptr<Link> link;
    int id;

    {
        std::lock_guard<std::mutex> lock(mutex_);

        id = next_id_++;
        link = std::make_shared<Link>(id, transport, io);

        // Forward message upward
        link->set_message_callback(
            [this](const mavlink_message_t& msg, int link_id)
            {
                if (msg.msgid == MAVLINK_MSG_ID_HEARTBEAT)
                {
                    std::lock_guard<std::mutex> lock(mutex_);
                    link_health_[link_id].last_heartbeat =
                        std::chrono::steady_clock::now();
                }
            
                if (message_callback_)
                    message_callback_(msg, link_id);
            });

        links_[id] = link;
    }

    return id;
}

void LinkManager::remove_link(int link_id)
{
    std::shared_ptr<Link> link;

    {
        std::lock_guard<std::mutex> lock(mutex_);

        auto it = links_.find(link_id);
        if (it == links_.end())
            return;

        link = it->second;
        links_.erase(it);
    }

    link->stop();
}

void LinkManager::start_link(int link_id)
{
    auto link = get_link(link_id);
    if (link)
        link->start();
}

void LinkManager::stop_link(int link_id)
{
    auto link = get_link(link_id);
    if (link)
        link->stop();
}

void LinkManager::send(int link_id,
                       const uint8_t* data,
                       std::size_t length)
{
    auto link = get_link(link_id);
    if (link)
        link->send(data, length);
}

void LinkManager::broadcast(const uint8_t* data,
                            std::size_t length)
{
    std::vector<std::shared_ptr<Link>> links_copy;

    {
        std::lock_guard<std::mutex> lock(mutex_);

        for (auto& pair : links_)
            links_copy.push_back(pair.second);
    }

    for (auto& link : links_copy)
        link->send(data, length);
}

void LinkManager::start_all()
{
    std::vector<std::shared_ptr<Link>> links_copy;

    {
        std::lock_guard<std::mutex> lock(mutex_);

        for (auto& pair : links_)
            links_copy.push_back(pair.second);
    }

    for (auto& link : links_copy)
        link->start();
}

void LinkManager::stop_all()
{
    std::vector<std::shared_ptr<Link>> links_copy;

    {
        std::lock_guard<std::mutex> lock(mutex_);

        for (auto& pair : links_)
            links_copy.push_back(pair.second);
    }

    for (auto& link : links_copy)
        link->stop();
}

void LinkManager::set_message_callback(MessageCallback cb)
{
    message_callback_ = std::move(cb);
}

std::shared_ptr<Link> LinkManager::get_link(int link_id)
{
    std::lock_guard<std::mutex> lock(mutex_);

    auto it = links_.find(link_id);
    if (it != links_.end())
        return it->second;

    return nullptr;
}

/*void LinkManager::monitor_links()
{
    while (true)
    {
        std::this_thread::sleep_for(std::chrono::seconds(1));

        std::vector<int> dead_links;

        {
            std::lock_guard<std::mutex> lock(mutex_);

            auto now = std::chrono::steady_clock::now();

            for (auto& [id, health] : link_health_)
            {
                auto diff = now - health.last_heartbeat;

                if (diff > heartbeat_timeout_)
                {
                    dead_links.push_back(id);
                }
            }
        }

        for (int id : dead_links)
        {
            std::cout << "Link " << id << " timed out\n";

            stop_link(id);
        }
    }
}*/