#include <iostream>
#include <asio.hpp>

#include "link_manager.h"
#include "vehicle_manager.h"
#include "udp.h"

int main()
{
    asio::io_context io;

    LinkManager link_manager;
    VehicleManager vehicle_manager;

    // Connect LinkManager → VehicleManager
    link_manager.set_message_callback(
        [&vehicle_manager](const mavlink_message_t& msg, int link_id)
        {
            vehicle_manager.handle_message(msg, link_id);
            if(msg.msgid == MAVLINK_MSG_ID_HEARTBEAT)
            {
                std::cout << "[Main] Received heartbeat from link " << link_id  << " Sys ID: " << msg.sysid << std::endl;
            }
        });

    // Create UDP transport
    auto transport =
        std::make_shared<UdpTransport>(io,"0.0.0.0",14550,"0.0.0.0",14550);

    int link_id =
        link_manager.add_link(transport,io);

    link_manager.start_link(link_id);

    std::cout << "TihanFly GCS started..." << std::endl;

    io.run();

    return 0;
}