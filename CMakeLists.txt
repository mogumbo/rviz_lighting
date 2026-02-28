cmake_minimum_required(VERSION 3.22)
project(rviz_lighting)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# 1. Find Dependencies
find_package(ament_cmake REQUIRED)
find_package(rviz_common REQUIRED)
find_package(rviz_rendering REQUIRED)
find_package(pluginlib REQUIRED)
# 2. Find Qt (ROS 2 Humble+ uses Qt5, older versions use Qt5)
find_package(Qt5 REQUIRED COMPONENTS Core Widgets)
set(QT_LIBRARIES Qt5::Widgets)
# 3. Handle Qt MOC files automatically
set(CMAKE_AUTOMOC ON)

# 4. Define the library
add_library(${PROJECT_NAME} SHARED
  src/AmbientLightDisplay.cpp
  src/AmbientLightDisplay.hpp
  src/LightDisplay.cpp
  src/LightDisplay.hpp
  src/LightVisual.cpp
  src/LightVisual.hpp
)
target_compile_options(${PROJECT_NAME} PUBLIC ${rviz_ogre_vendor_CXX_FLAGS})

target_link_libraries(${PROJECT_NAME}
  rviz_common::rviz_common
  rviz_rendering::rviz_rendering
  ${QT_LIBRARIES}
)

# 6. Include directories (Ament handles most of this via target_link_libraries)
target_include_directories(${PROJECT_NAME} PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

# 7. Plugin Registration
# This replaces the manual install(FILES ...) for the XML in many cases,
# though we still need to install the file.
pluginlib_export_plugin_description_file(rviz_common plugin_description.xml)

# 8. Install
install(TARGETS ${PROJECT_NAME}
  EXPORT export_${PROJECT_NAME}
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION bin
)

install(FILES plugin_description.xml
  DESTINATION share/${PROJECT_NAME}
)

install(DIRECTORY launch config
  DESTINATION share/${PROJECT_NAME}
)

ament_package()