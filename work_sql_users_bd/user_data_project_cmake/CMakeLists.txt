add_executable(user_data_project_cmake
    user_data_project_cmake.cpp
    Database.cpp
    Database.hpp
)

find_package(libpqxx CONFIG REQUIRED)

target_link_libraries(user_data_project_cmake PRIVATE libpqxx::pqxx)

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET user_data_project_cmake PROPERTY CXX_STANDARD 20)
endif()


