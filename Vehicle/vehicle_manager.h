#pragma once

#include <unordered_map>
#include <memory>
#include <mutex>

#include <mavlink/ardupilotmega/mavlink.h>

#include "vehicle.h"

class VehicleManager
{
public:

    void handle_message(const mavlink_message_t& msg, int link_id);

    void check_timeouts();

    Vehicle get_vehicle(int sysid);

private:

    std::unordered_map<int, std::shared_ptr<Vehicle>> vehicles_;

    std::mutex mutex_;
};