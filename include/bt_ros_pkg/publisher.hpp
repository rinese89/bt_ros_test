#pragma once

#include <behaviortree_cpp/action_node.h>
#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/string.hpp>

#include <chrono>
#include <thread>

class PublishMessageNode : public BT::SyncActionNode
{
public:
    PublishMessageNode(const std::string& name, const BT::NodeConfiguration& config,
                       const rclcpp::Node::SharedPtr& ros_node)
        : BT::SyncActionNode(name, config), node_(ros_node)
    {
        pub_ = node_->create_publisher<std_msgs::msg::String>("bt_topic", 10);

        //timer_ = this->create_wall_timer(
        //    500ms, std::bind(&PublishMessageNode::timer_callback, this));
    }

    BT::NodeStatus tick() override;

    static BT::PortsList providedPorts() { return {}; }

private:
    rclcpp::Node::SharedPtr node_;
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr pub_;
    //rclcpp::TimerBase
};
