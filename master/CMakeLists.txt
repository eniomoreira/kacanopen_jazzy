cmake_minimum_required(VERSION 3.8)

message(STATUS "Configuring master")

file(GLOB TARGET_SRC
	"src/*.cpp"
)

# Create library
set(TARGET_NAME kacanopen_master)
add_library(${TARGET_NAME} SHARED ${TARGET_SRC})
set_property(TARGET ${TARGET_NAME} PROPERTY CXX_STANDARD 14)

# Boost filesystem required! See ../CMakeLists.txt
target_link_libraries(${TARGET_NAME} ${Boost_SYSTEM_LIBRARY} ${Boost_FILESYSTEM_LIBRARY} ${CMAKE_THREAD_LIBS_INIT} kacanopen_core)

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
