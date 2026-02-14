#pragma once 

class ITransport {
public:
    virtual ~ITransport() = default;

    virtual void start() = 0;
    virtual void stop() = 0;

    virtual void async_send(const uint8_t* data, size_t length) = 0;
    virtual void set_receive_callback(std::function<void(const uint8_t*, size_t)> cb) = 0;

    std::function<void(const uint8_t*, size_t)> on_receive;
};
