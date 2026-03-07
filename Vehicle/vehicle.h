#pragma once

#include <mavlink/ardupilotmega/mavlink.h>
#include <chrono>
#include <iostream>

class Vehicle
{
public:

    Vehicle(int sysid, int compid, int link_id);

    void process_message(const mavlink_message_t& msg);

    bool is_alive() const;

    int sysid() const;
    int link_id() const;

private:

    int sysid_;
    int compid_;
    int link_id_;

    std::chrono::steady_clock::time_point last_heartbeat_;

    // Example telemetry (expand later)
    float roll_{0};
    float pitch_{0};
    float yaw_{0};
};