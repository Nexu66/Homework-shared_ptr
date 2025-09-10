add_executable(test test.cpp ${CMAKE_SOURCE_DIR}/include/MySharedPtr.hpp)

target_include_directories(test PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_link_directories(test PRIVATE ${CMAKE_SOURCE_DIR}/external/googletest/build/lib)
target_link_libraries(test PRIVATE gtest_main gtest gmock)

target_link_options(test PRIVATE
  $<$<CONFIG:Debug>:-fsanitize=address>
)

add_custom_command(TARGET test POST_BUILD COMMAND ./test WORKING_DIRECTORY ${CMAKE_BINARY_DIR}/test)