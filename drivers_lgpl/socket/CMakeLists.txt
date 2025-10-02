cmake_minimum_required(VERSION 3.8)

message(STATUS "Configuring socket driver")

set(LIB_NAME can_socket)

file(GLOB TARGET_SRC
	"*.c"
)

add_library(${LIB_NAME} SHARED ${TARGET_SRC})

# Install
install(TARGETS ${LIB_NAME}
	EXPORT kacanopen_targets
	ARCHIVE DESTINATION lib
	LIBRARY DESTINATION lib
	RUNTIME DESTINATION bin
)
