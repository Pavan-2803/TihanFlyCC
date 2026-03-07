#include "vehicle_manager.h"

void VehicleManager::handle_message(const mavlink_message_t& msg, int link_id)
{
    int sysid = msg.sysid;
    int compid = msg.compid;

    std::shared_ptr<Vehicle> vehicle;

    {
        std::lock_guard<std::mutex> lock(mutex_);

        auto it = vehicles_.find(sysid);

        if (it == vehicles_.end())
        {
            // New vehicle discovered
            vehicle = std::make_shared<Vehicle>(sysid, compid, link_id);

            vehicles_[sysid] = vehicle;
        }
        else
        {
            vehicle = it->second;
        }
    }

    // Pass message to vehicle
    vehicle->process_message(msg);
}

void VehicleManager::check_timeouts()
{
    std::lock_guard<std::mutex> lock(mutex_);

    for (auto it = vehicles_.begin(); it != vehicles_.end(); )
    {
        if (!it->second->is_alive())
        {
            std::cout << "[VehicleManager] Vehicle "
                      << it->first
                      << " disconnected"
                      << std::endl;

            it = vehicles_.erase(it);
        }
        else
        {
            ++it;
        }
    }
} 