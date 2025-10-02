cmake_minimum_required(VERSION 3.8)

message(STATUS "Configuring lincan driver")

set(TARGET_NAME can_lincan)

file(GLOB TARGET_SRC
	"*.c"
)

add_library(${TARGET_NAME} SHARED ${TARGET_SRC})

# Install
install(TARGETS ${TARGET_NAME}
	EXPORT kacanopen_targets
	ARCHIVE DESTINATION lib
	LIBRARY DESTINATION lib
	RUNTIME DESTINATION bin
)
