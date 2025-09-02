#include <rclcpp/rclcpp.hpp>

#include <behaviortree_cpp/bt_factory.h>
#include <behaviortree_cpp/tree_node.h>

#include "bt_ros_pkg/publisher.hpp"
#include "bt_ros_pkg/condition.hpp"
//#include "bt_ros_pkg/cmd_vel_pub_node.hpp"

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = rclcpp::Node::make_shared("bt_ros2_node");

    BT::BehaviorTreeFactory factory;

    factory.registerNodeType<PublishMessageNode>("PublishMessage", node);
    factory.registerSimpleCondition("CheckBattery", std::bind(CheckBattery, 50));


    auto tree = factory.createTreeFromFile("/home/rinese/bt_ros_ws/src/bt_ros_pkg/config/tree_pub.xml");

    // Ejecutamos una vez el tick del arbol
    //tree.tickOnce();


    // Ticks periódicos pero llamando con tickOnce
    rclcpp::Rate rate(1);  // Hz

    while (rclcpp::ok())
    {
        tree.tickOnce();
        // Para manejar timers/subs si los hay.
        // No bloquea. Callbacks pendientes:
        //rclcpp::spin_some(node); 
        rate.sleep();
    }

    rclcpp::shutdown();
    return 0;
}
