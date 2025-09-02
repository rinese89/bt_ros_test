#pragma once

#include <behaviortree_cpp/action_node.h>
#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/TwistStamped>

#include <chrono>
#include <thread>

class CmdVelPubNode : public BT::SyncActionNode
{
public:
    CmdVelPubNode(const std::string& name, const BT::NodeConfiguration& config,
                       const rclcpp::Node::SharedPtr& ros_node)
        : BT::SyncActionNode(name, config), node_(ros_node)
    {
        pub_ = node_->create_publisher<geometry_msgs::msg::TwistStamped>("/diff_drive_controller/cmd_vel", 10);

    }

    BT::NodeStatus tick() override;

    static BT::PortsList providedPorts() { return {}; }

private:
    rclcpp::Node::SharedPtr node_;
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr pub_;
    //rclcpp::TimerBase
};
