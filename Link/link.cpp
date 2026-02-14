#include "link.h"
#include <iostream>

Link::Link(int id,
           std::shared_ptr<ITransport> transport,asio::io_context& io)
    : link_id_(id),
      transport_(std::move(transport)),
      io_(io),
      status_(Status::Disconnected)
{
}

void Link::start()
{
    auto self = shared_from_this();
    // Bind transport → parser
    transport_->set_receive_callback(
        [self](const uint8_t* data,
               std::size_t length)
        {
            self->handle_raw_data(data, length);
        });

    // Bind parser → link
    parser_.set_message_callback(
        [self](const mavlink_message_t& msg)
        {
            self->handle_message(msg);
        });

    transport_->start();

    status_ = Status::Connected;
    last_heartbeat_ = std::chrono::steady_clock::now();
}

void Link::stop()
{
    transport_->stop();
    status_ = Status::Disconnected;
}

void Link::send(const uint8_t* data,
                std::size_t length)
{
    if (status_ != Status::Connected)
        return;

    transport_->async_send(data, length);
}

void Link::set_message_callback(MessageCallback cb)
{
    message_callback_ = std::move(cb);
}

void Link::handle_raw_data(const uint8_t* data,
                           std::size_t length)
{
    parser_.parse_bytes(data, length);
}

void Link::handle_message(const mavlink_message_t& msg)
{
    if (msg.msgid == MAVLINK_MSG_ID_HEARTBEAT)
    {
        last_heartbeat_ = std::chrono::steady_clock::now();
    }

    if (message_callback_)
        message_callback_(msg, link_id_);
}

Link::Status Link::status() const
{
    return status_;
}

int Link::id() const
{
    return link_id_;
}
