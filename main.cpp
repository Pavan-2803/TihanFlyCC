#include <iostream>
#include <thread>
#include "udp.h"

int main()
{
    asio::io_context io;

    UdpTransport udp(io,
                     "0.0.0.0", 14555,
                     "127.0.0.1", 14555);

    udp.set_receive_callback(
        [](const uint8_t* data, std::size_t length)
        {
            std::cout << "Received " << length << " bytes: ";
            for (size_t i = 0; i < length; ++i)
                std::cout << int(data[i]) << " ";
            std::cout << std::endl;
        });

    udp.start();

    std::thread io_thread([&]() {
        io.run();
    });

    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    uint8_t test_data[] = {10, 20, 30, 40};
    udp.async_send(test_data, sizeof(test_data));

    std::this_thread::sleep_for(std::chrono::seconds(2));

    udp.stop();
    io.stop();
    io_thread.join();

    return 0;
}
