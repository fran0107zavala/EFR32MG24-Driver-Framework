# Define minimal required version of CMake.
cmake_minimum_required(VERSION "3.25")

# Project definition
project(
	blink_kernel_freertos
	VERSION 1.0
	LANGUAGES C CXX ASM
)

# Include the definition of the slc_blink_kernel_freertos target,
# which contains the content of the SLC project
include(blink_kernel_freertos.cmake)

# Framework location. Defaults to the "EmbeddedFramework" folder next to the
# Simplicity Studio project; override with -DFRAMEWORK_DIR=<path>.
set(FRAMEWORK_DIR "${CMAKE_CURRENT_LIST_DIR}/../EmbeddedFramework"
    CACHE PATH "Root of the EFR32MG24 Driver Framework")

# GLOB_RECURSE also picks up the MCAL subfolders (GPIO, I2C, PWM, Uart)
file(GLOB_RECURSE APP_SOURCES CONFIGURE_DEPENDS
    "${FRAMEWORK_DIR}/App/*.c"
    "${FRAMEWORK_DIR}/ECU_Abstraction/*.c"
    "${FRAMEWORK_DIR}/MCAL/*.c"
    "${FRAMEWORK_DIR}/Memory/*.c"
    "${FRAMEWORK_DIR}/OS/*.c"
    "${FRAMEWORK_DIR}/Service/*.c"
)

add_executable(blink_kernel_freertos
    ${APP_SOURCES}
)

target_include_directories(blink_kernel_freertos PUBLIC
    ${FRAMEWORK_DIR}/App
    ${FRAMEWORK_DIR}/ECU_Abstraction
    ${FRAMEWORK_DIR}/MCAL/GPIO
    ${FRAMEWORK_DIR}/MCAL/I2C
    ${FRAMEWORK_DIR}/MCAL/PWM
    ${FRAMEWORK_DIR}/MCAL/Uart
    ${FRAMEWORK_DIR}/Memory
    ${FRAMEWORK_DIR}/OS
    ${FRAMEWORK_DIR}/Service
)

target_compile_definitions(blink_kernel_freertos PUBLIC
    # Add additional macros here
)

target_compile_options(blink_kernel_freertos PUBLIC
    # Set additional compiler flags here
)

target_link_options(blink_kernel_freertos PUBLIC
    # Set additional linker flags here
)

# Link with the content defined in the SLC project
target_link_libraries(blink_kernel_freertos PRIVATE
    slc
)

# Include managed project content if available
include(blink_kernel_freertos_project.cmake OPTIONAL RESULT_VARIABLE managed_project)
if(managed_project)
    message(STATUS "Using managed project content from ${managed_project}")
endif()

# Force the gcc linker command
set_target_properties(blink_kernel_freertos PROPERTIES LINKER_LANGUAGE C)

# Create .bin, .hex and .s37 artifacts after building the project
add_custom_command(TARGET blink_kernel_freertos
    POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} ${OBJCOPY_SREC_CMD} "$<TARGET_FILE:blink_kernel_freertos>" "$<TARGET_FILE_DIR:blink_kernel_freertos>/$<TARGET_FILE_BASE_NAME:blink_kernel_freertos>.s37"
    COMMAND ${CMAKE_OBJCOPY} ${OBJCOPY_IHEX_CMD} "$<TARGET_FILE:blink_kernel_freertos>" "$<TARGET_FILE_DIR:blink_kernel_freertos>/$<TARGET_FILE_BASE_NAME:blink_kernel_freertos>.hex"
    COMMAND ${CMAKE_OBJCOPY} ${OBJCOPY_BIN_CMD}  "$<TARGET_FILE:blink_kernel_freertos>" "$<TARGET_FILE_DIR:blink_kernel_freertos>/$<TARGET_FILE_BASE_NAME:blink_kernel_freertos>.bin" 
)

# Run post-build pipeline to perform additional post-processing
if(post_build_command)
add_custom_command(TARGET blink_kernel_freertos
    POST_BUILD
    WORKING_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}/..
    COMMAND ${post_build_command}
)
endif()