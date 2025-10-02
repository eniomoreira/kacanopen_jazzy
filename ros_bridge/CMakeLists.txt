cmake_minimum_required(VERSION 3.8)

message(STATUS "Configuring ros_bridge")

file(GLOB TARGET_SRC
	"src/bridge.cpp"
	"src/entry_publisher.cpp"
	"src/entry_subscriber.cpp"
	"src/joint_state_publisher.cpp"
	"src/joint_state_subscriber.cpp"
)
# TODO: Convert these hardware interface files to ROS2 properly
# "src/kacanopen_hardware.cpp"
# "src/kacanopen_manager.cpp" 
# "src/kacanopen_motor.cpp"

# Create library
set(TARGET_NAME kacanopen_ros_bridge)
add_library(${TARGET_NAME} SHARED ${TARGET_SRC})
set_property(TARGET ${TARGET_NAME} PROPERTY CXX_STANDARD 17)
target_link_libraries(${TARGET_NAME} kacanopen_master)

# ROS2 dependencies
ament_target_dependencies(${TARGET_NAME}
	rclcpp
	std_msgs
	sensor_msgs
	diagnostic_updater
	rclcpp_components
)

# Install library with proper ROS2 installation
install(TARGETS ${TARGET_NAME}
	EXPORT kacanopen_targets
	ARCHIVE DESTINATION lib
	LIBRARY DESTINATION lib
	RUNTIME DESTINATION bin
)

install(DIRECTORY include/
	DESTINATION include/${PROJECT_NAME}
)

add_executable(kacanopen_node node/kacanopen_node.cpp)
set_property(TARGET kacanopen_node PROPERTY CXX_STANDARD 17)
target_link_libraries(kacanopen_node kacanopen_core kacanopen_ros_bridge kacanopen_master)

ament_target_dependencies(kacanopen_node
	rclcpp
	std_msgs
	sensor_msgs
	diagnostic_updater
)

install(TARGETS kacanopen_node
	DESTINATION lib/${PROJECT_NAME}
)
