cmake_minimum_required(VERSION 3.8)

message(STATUS "Configuring espeleo")

file(GLOB TARGETS_SRC
	# Temporarily exclude test files that need more conversion work
	# "*.cpp"
	# "test/*.cpp"
)

if (NOT(${NO_ROS}))
	file(GLOB TARGETS_SRC_ROS
		"src/espeleo_bridge.cpp"
		# Exclude callback_test_problem.cpp temporarily - needs test class implementations
		# "src/callback_test_problem.cpp"
	)
	list(APPEND TARGETS_SRC ${TARGETS_SRC_ROS})
endif()

foreach(TARGET_SRC ${TARGETS_SRC})

	get_filename_component(TARGET_NAME ${TARGET_SRC} NAME_WE)
	set(TARGET_NAME "kacanopen_${TARGET_NAME}")
	add_executable(${TARGET_NAME} ${TARGET_SRC})
	set_property(TARGET ${TARGET_NAME} PROPERTY CXX_STANDARD 17)
	target_link_libraries(${TARGET_NAME} kacanopen_core)
	target_link_libraries(${TARGET_NAME} kacanopen_master)
	target_link_libraries(${TARGET_NAME} kacanopen_ros_bridge)

	if (NOT(${NO_ROS}))
		# ROS2 dependencies
		ament_target_dependencies(${TARGET_NAME}
			rclcpp
			std_msgs
			sensor_msgs
			std_srvs
			diagnostic_updater
		)
	endif()
	
	list(APPEND KACANOPEN_TARGET_NAMES ${TARGET_NAME})

endforeach(TARGET_SRC ${TARGETS_SRC})

# Install
if (${INSTALL_EXAMPLES})
	kacanopen_install("${KACANOPEN_TARGET_NAMES}" FALSE)
endif()