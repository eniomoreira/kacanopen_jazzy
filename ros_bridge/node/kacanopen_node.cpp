#include <rclcpp/rclcpp.hpp>
#include "master.h"
#include "bridge.h"
#include <vector>
#include <chrono>
#include <thread>

int main(int argc, char** argv) {
  rclcpp::init(argc, argv);
  auto node = rclcpp::Node::make_shared("kacanopen_node");

  // Set the name of your CAN bus. "slcan0" is a common bus name
  // for the first SocketCAN device on a Linux system.
  std::string busname = "vcan0";
  node->declare_parameter("busname", busname);
  node->get_parameter("busname", busname);

  // Set the baudrate of your CAN bus. Most drivers support the values
  // "1M", "500K", "125K", "100K", "50K", "20K", "10K" and "5K".
  std::string baudrate = "500K";
  node->declare_parameter("baudrate", baudrate);
  node->get_parameter("baudrate", baudrate);

  RCLCPP_INFO(node->get_logger(), "Starting KaCanOpen node...");
  RCLCPP_INFO(node->get_logger(), "Using CAN bus: %s, baudrate: %s", busname.c_str(), baudrate.c_str());

  kaco::Master master;
  
  if (!master.start(busname, baudrate)) {
    RCLCPP_ERROR(node->get_logger(), "Starting master failed.");
    return -1;
  }

  RCLCPP_INFO(node->get_logger(), "CANopen master started successfully");

  // Initialize ROS bridge
  kaco::Bridge bridge(node);

  std::this_thread::sleep_for(std::chrono::seconds(1));
  size_t num_devices_required = 1;
  while (master.num_devices() < num_devices_required && rclcpp::ok()) {
    RCLCPP_INFO_STREAM(node->get_logger(), "Number of devices found: " << master.num_devices() << ". Waiting for " << num_devices_required << ".");
    RCLCPP_INFO(node->get_logger(), "Trying to discover more nodes via NMT Node Guarding...");
    master.core.nmt.discover_nodes();
    std::this_thread::sleep_for(std::chrono::seconds(1));
  }

  RCLCPP_INFO(node->get_logger(), "Found %zu CANopen devices", master.num_devices());

  // Main loop - just keep spinning
  RCLCPP_INFO(node->get_logger(), "KaCanOpen node running...");
  bridge.run();

  rclcpp::shutdown();
  return 0;
}
