cmake_minimum_required(VERSION 3.8)
project(bt_ros_pkg)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(behaviortree_cpp REQUIRED)
find_package(std_msgs)

include_directories(
  include
)

add_executable(bt_publisher
    src/main.cpp
    src/publisher.cpp
    src/condition.cpp
    )

ament_target_dependencies(bt_publisher
    rclcpp
    std_msgs
    behaviortree_cpp
)

install(TARGETS
  bt_publisher
  DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY
  DESTINATION share/${PROJECT_NAME}/config
)

ament_package()
