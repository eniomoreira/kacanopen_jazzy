cmake_minimum_required(VERSION 3.8)

message(STATUS "Configuring virtual driver")

set(LIB_NAME can_virtual)

file(GLOB LIB_SRC
	"*.c"
)

add_library(${LIB_NAME} SHARED ${LIB_SRC})

# Install
install(TARGETS ${LIB_NAME}
	EXPORT kacanopen_targets
	ARCHIVE DESTINATION lib
	LIBRARY DESTINATION lib
	RUNTIME DESTINATION bin
)
