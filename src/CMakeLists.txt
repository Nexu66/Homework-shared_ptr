add_executable(main main.cpp ${CMAKE_SOURCE_DIR}/include/MySharedPtr.hpp)
target_include_directories(main PRIVATE ${CMAKE_SOURCE_DIR}/include)

target_compile_options(main PRIVATE
  $<$<CONFIG:Debug>:-O0>
  $<$<CONFIG:Debug>:-Wall>
)

target_link_options(main PRIVATE
  $<$<CONFIG:Debug>:-fsanitize=address>
)
