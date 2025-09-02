#include "bt_ros_pkg/condition.hpp"

BT::NodeStatus CheckBattery(int a)
{
    std::cout << "[ Battery: OK ]" << a << std::endl;
    return BT::NodeStatus::SUCCESS;
}