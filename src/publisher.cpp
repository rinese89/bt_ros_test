#include "bt_ros_pkg/publisher.hpp"

BT::NodeStatus PublishMessageNode::tick()
{
    static int i = 0;
    std_msgs::msg::String msg;
    msg.data = "Hello from Behavior Tree!";
    i++;
    pub_->publish(msg);
    RCLCPP_INFO(node_->get_logger(), "Published message from BT node %d",i);

    std::this_thread::sleep_for(std::chrono::milliseconds(500));

    return BT::NodeStatus::SUCCESS;
    //return BT::NodeStatus::RUNNING; No se puede deolver Running con "BT::SyncActionNode"
}
