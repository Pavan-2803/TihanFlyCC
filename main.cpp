// // #include <iostream>
// // #include <thread>
// // #include <atomic>
// // #include <asio.hpp>

// // #include "udp.h"
// // #include "link.h"
// // #include "link_manager.h"

// // extern "C" {
// // #include <mavlink/ardupilotmega/mavlink.h>
// // }

// // int main()
// // {
// //     std::cout << "Starting TihanFly++ Link Test\n";

// //     asio::io_context io;

// //     std::thread io_thread([&io]() {
// //         io.run();
// //     });

// //     auto udp_transport = std::make_shared<UdpTransport>(
// //         io,
// //         "0.0.0.0", 14550,     // Local bind (avoid conflict)
// //         "127.0.0.1", 14550    // SITL port
// //     );

// //     LinkManager link_manager;

// //     int link_id = link_manager.add_link(udp_transport, io);

// //     std::atomic<uint8_t> vehicle_sysid{0};
// //     std::atomic<uint8_t> vehicle_compid{0};
// //     std::atomic<bool> armed_ack_received{false};

// //     link_manager.set_message_callback(
// //         [&](const mavlink_message_t& msg, int link_id)
// //         {
// //             std::cout << "Received message on link " << link_id
// //                       << ": msgid=" << int(msg.msgid)
// //                       << " sysid=" << int(msg.sysid)
// //                       << " compid=" << int(msg.compid) << "\n";
// //             switch (msg.msgid)
// //             {
// //                 case MAVLINK_MSG_ID_HEARTBEAT:
// //                 {
// //                     vehicle_sysid = msg.sysid;
// //                     vehicle_compid = msg.compid;

// //                     std::cout << "HEARTBEAT from sysid="
// //                               << int(vehicle_sysid)
// //                               << " compid="
// //                               << int(vehicle_compid)
// //                               << "\n";
// //                     break;
// //                 }

// //                 case MAVLINK_MSG_ID_COMMAND_ACK:
// //                 {
// //                     mavlink_command_ack_t ack;
// //                     mavlink_msg_command_ack_decode(&msg, &ack);

// //                     if (ack.command == MAV_CMD_COMPONENT_ARM_DISARM)
// //                     {
// //                         std::cout << "ARM ACK received, result: "
// //                                   << int(ack.result) << "\n";
// //                         armed_ack_received = true;
// //                     }
// //                     break;
// //                 }

// //                 default:
// //                     break;
// //             }
// //         });

// //     link_manager.start_link(link_id);

// //         // Send initial heartbeat from GCS
// //     mavlink_message_t gcs_heartbeat;
// //     uint8_t buffer[MAVLINK_MAX_PACKET_LEN];

// //     mavlink_msg_heartbeat_pack(
// //         255, 0,                  // GCS sysid/compid
// //         &gcs_heartbeat,
// //         MAV_TYPE_GCS,
// //         MAV_AUTOPILOT_INVALID,
// //         0, 0, 0);

// //     uint16_t len =
// //         mavlink_msg_to_send_buffer(buffer, &gcs_heartbeat);

// //     link_manager.send(link_id, buffer, len);


// //     //std::cout << "Waiting for heartbeat...\n";


// //     // Wait for heartbeat
// //     while (vehicle_sysid == 0)
// //         std::this_thread::sleep_for(std::chrono::milliseconds(100));

// //     std::cout << "Sending ARM command...\n";

// //     // -------------------------
// //     // Build ARM command
// //     // -------------------------
// //     mavlink_message_t arm_msg;

// //     mavlink_msg_command_long_pack(
// //         255, 0,                 // GCS sysid, compid
// //         &arm_msg,
// //         vehicle_sysid,
// //         vehicle_compid,
// //         MAV_CMD_COMPONENT_ARM_DISARM,
// //         0,                      // confirmation
// //         1, 0, 0, 0, 0, 0, 0);   // param1=1 => ARM

// //     len =
// //         mavlink_msg_to_send_buffer(buffer, &arm_msg);

// //     // Send using LinkManager
// //     link_manager.send(link_id, buffer, len);

// //     std::cout << "ARM command sent. Waiting for ACK...\n";

// //     while (!armed_ack_received)
// //         std::this_thread::sleep_for(std::chrono::milliseconds(100));

// //     std::cout << "Vehicle armed successfully.\n";

// //     std::cout << "Press Enter to exit...\n";
// //     std::cin.get();

// //     link_manager.stop_link(link_id);
// //     io.stop();
// //     io_thread.join();

// //     return 0;
// // }
// #include <iostream>
// #include <thread>
// #include <atomic>
// #include <asio.hpp>

// #include "udp.h"
// #include "link.h"
// #include "link_manager.h"

// extern "C" {
// #include <mavlink/ardupilotmega/mavlink.h>
// }


// void send_heartbeat(LinkManager& manager, int link_id, uint8_t sysid, uint8_t compid)
// {
//     mavlink_message_t heartbeat;
//     uint8_t buffer[MAVLINK_MAX_PACKET_LEN];

//     mavlink_msg_heartbeat_pack(
//         sysid, compid,
//         &heartbeat,
//         MAV_TYPE_GCS,
//         MAV_AUTOPILOT_INVALID,
//         0, 0, 0);

//     uint16_t len =
//         mavlink_msg_to_send_buffer(buffer, &heartbeat);

//     manager.send(link_id, buffer, len);
// }

// int main()
// {
//     std::cout << "Starting TihanFly++ ARM Test\n";

//     asio::io_context io;

//     // Keep io alive
//     asio::executor_work_guard<asio::io_context::executor_type>
//         work_guard(io.get_executor());

//     std::thread io_thread([&io]() {
//         io.run();
//     });

//     // ----------------------------
//     // Bind to 14551 (NOT 14550)
//     // ----------------------------
//     auto udp_transport = std::make_shared<UdpTransport>(
//         io,
//         "0.0.0.0", 14551,   // GCS port
//         "127.0.0.1", 14550  // SITL port
//     );

//     LinkManager link_manager;

//     int link_id = link_manager.add_link(udp_transport,io);

//     std::atomic<uint8_t> vehicle_sysid{0};
//     std::atomic<uint8_t> vehicle_compid{0};
//     std::atomic<bool> arm_ack_received{false};


//     link_manager.set_message_callback(
//         [&](const mavlink_message_t& msg, int)
//         {
//             switch (msg.msgid)
//             {
//                 case MAVLINK_MSG_ID_HEARTBEAT:
//                 {
//                     vehicle_sysid = msg.sysid;
//                     vehicle_compid = msg.compid;

//                     std::cout << "HEARTBEAT from sysid="
//                               << int(vehicle_sysid)
//                               << " compid="
//                               << int(vehicle_compid)
//                               << "\n";

//                     send_heartbeat(link_manager, link_id, 255, 190); // Respond with GCS heartbeat

//                     break;
//                 }

//                 case MAVLINK_MSG_ID_COMMAND_ACK:
//                 {
//                     mavlink_command_ack_t ack;
//                     mavlink_msg_command_ack_decode(&msg, &ack);

//                     if (ack.command == MAV_CMD_COMPONENT_ARM_DISARM)
//                     {
//                         std::cout << "ARM ACK result: "
//                                   << int(ack.result) << "\n";

//                         arm_ack_received = true;
//                     }
//                     break;
//                 }

//                 default:
//                     break;
//             }
//         });

//     link_manager.start_link(link_id);

//     std::cout << "Waiting for vehicle heartbeat...\n";

//     // Wait for first heartbeat
//     while (vehicle_sysid == 0)
//         std::this_thread::sleep_for(std::chrono::milliseconds(100));

//     std::cout << "Sending ARM command...\n";

//     // ----------------------------
//     // Build ARM command
//     // ----------------------------
//     mavlink_message_t arm_msg;
//     uint8_t buffer[MAVLINK_MAX_PACKET_LEN];

//     mavlink_msg_command_long_pack(
//         255, 0,                   // GCS sysid/compid
//         &arm_msg,
//         vehicle_sysid,
//         vehicle_compid,
//         MAV_CMD_COMPONENT_ARM_DISARM,
//         0,                        // confirmation
//         1, 0, 0, 0, 0, 0, 0);     // param1 = 1 (ARM)

//     uint16_t len =
//         mavlink_msg_to_send_buffer(buffer, &arm_msg);

//     link_manager.send(link_id, buffer, len);

//     std::cout << "ARM command sent. Waiting for ACK...\n";

//     while (!arm_ack_received)
//         std::this_thread::sleep_for(std::chrono::milliseconds(100));

//     std::cout << "Vehicle armed successfully.\n";

//     std::cout << "Press ENTER to exit...\n";
//     std::cin.get();

//     link_manager.stop_link(link_id);

//     work_guard.reset();
//     io.stop();
//     io_thread.join();

//     std::cout << "Exiting...\n";
//     return 0;
// }
#include <iostream>
#include <asio.hpp>

#include "udp.h"
#include "link.h"
#include "link_manager.h"

extern "C" {
#include <mavlink/ardupilotmega/mavlink.h>
}

using namespace std::chrono_literals;



int main()
{
    std::cout << "Starting TihanFly++ ARM Test\n";

    asio::io_context io;

    // Bind to 14551 (NOT 14550)
    auto udp_transport = std::make_shared<UdpTransport>(
        io,
        "0.0.0.0", 14551,
        "127.0.0.1", 14550
    );

    LinkManager link_manager;

    int link_id = link_manager.add_link(udp_transport, io);

    uint8_t vehicle_sysid = 0;
    uint8_t vehicle_compid = 0;

    asio::steady_timer arm_timer(io);

    link_manager.set_message_callback(
        [&](const mavlink_message_t& msg, int)
        {
            switch (msg.msgid)
            {
                case MAVLINK_MSG_ID_HEARTBEAT:
                {
                    vehicle_sysid = msg.sysid;
                    vehicle_compid = msg.compid;

                    std::cout << "HEARTBEAT from sysid="
                              << int(vehicle_sysid)
                              << " compid="
                              << int(vehicle_compid)
                              << "\n";

                    // Send GCS heartbeat back
                    mavlink_message_t hb_msg;
                    uint8_t buffer[MAVLINK_MAX_PACKET_LEN];

                    mavlink_msg_heartbeat_pack(
                        255, 190,
                        &hb_msg,
                        MAV_TYPE_GCS,
                        MAV_AUTOPILOT_INVALID,
                        0, 0, 0);

                    uint16_t len =
                        mavlink_msg_to_send_buffer(buffer, &hb_msg);

                    link_manager.send(link_id, buffer, len);

                    // Schedule ARM once
                    arm_timer.expires_after(1s);
                    arm_timer.async_wait(
                        [&](const std::error_code& ec)
                        {
                            if (!ec)
                            {
                                std::cout << "Sending ARM command...\n";

                                mavlink_message_t arm_msg;
                                uint8_t arm_buffer[MAVLINK_MAX_PACKET_LEN];

                                mavlink_msg_command_long_pack(
                                0,0,
                                    &arm_msg,
                                    vehicle_sysid,
                                    vehicle_compid,
                                    MAV_CMD_COMPONENT_ARM_DISARM,
                                    0,
                                    1, 0, 0, 0, 0, 0, 0);

                                uint16_t arm_len =
                                    mavlink_msg_to_send_buffer(
                                        arm_buffer, &arm_msg);

                                link_manager.send(link_id,
                                                  arm_buffer,
                                                  arm_len);
                            }
                        });

                    break;
                }

                case MAVLINK_MSG_ID_COMMAND_ACK:
                {
                    mavlink_command_ack_t ack;
                    mavlink_msg_command_ack_decode(&msg, &ack);

                    if (ack.command == MAV_CMD_COMPONENT_ARM_DISARM)
                    {
                        std::cout << "ARM ACK result: "
                                  << int(ack.result) << "\n";
                    }
                    break;
                }

                default:
                    break;
            }
        });

    link_manager.start_link(link_id);

    //start GCS HEARTBEAT ONCE VEHICLE IS CONNECTED
    std::cout << "Running IO loop...\n";

    io.run();   // Runs in main thread

    return 0;
}
