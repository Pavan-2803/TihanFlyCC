#include "vehicle.h"

Vehicle::Vehicle(int sysid, int compid, int link_id)
    : sysid_(sysid),
      compid_(compid),
      link_id_(link_id)
{
    last_heartbeat_ = std::chrono::steady_clock::now();

    std::cout << "[Vehicle] Created vehicle sysid="
              << sysid_ << std::endl;
}

void Vehicle::process_message(const mavlink_message_t& msg)
{
    switch(msg.msgid)
    {
        case MAVLINK_MSG_ID_HEARTBEAT:
        {
            last_heartbeat_ = std::chrono::steady_clock::now();
            break;
        }

        case MAVLINK_MSG_ID_ATTITUDE:
        {
            mavlink_attitude_t attitude;
            mavlink_msg_attitude_decode(&msg, &attitude);

            roll_ = attitude.roll;
            pitch_ = attitude.pitch;
            yaw_ = attitude.yaw;

            break;
        }

        default:
            break;
    }
}

bool Vehicle::is_alive() const
{
    auto now = std::chrono::steady_clock::now();

    auto diff = now - last_heartbeat_;

    return diff < std::chrono::seconds(5);
}

int Vehicle::sysid() const
{
    return sysid_;
}

int Vehicle::link_id() const
{
    return link_id_;
}   