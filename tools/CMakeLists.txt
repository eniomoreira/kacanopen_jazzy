cmake_minimum_required(VERSION 3.8)

message(STATUS "Configuring tools")

file(GLOB TARGET_SRC
		"src/*.cpp"
		)

include_directories(${CMAKE_CURRENT_LIST_DIR}/include)

# Create library
set(TARGET_NAME kacanopen_tools)
add_library(${TARGET_NAME} SHARED ${TARGET_SRC})
set_property(TARGET ${TARGET_NAME} PROPERTY CXX_STANDARD 14)
target_link_libraries(${PROJECT_NAME}_tools
		${CMAKE_DL_LIBS}
		${CMAKE_THREAD_LIBS_INIT}
		${catkin_LIBRARIES}
		)

# Install
install(TARGETS ${TARGET_NAME}
	EXPORT kacanopen_targets
	ARCHIVE DESTINATION lib
	LIBRARY DESTINATION lib
	RUNTIME DESTINATION bin
)

install(DIRECTORY include/
	DESTINATION include/${PROJECT_NAME}
)
