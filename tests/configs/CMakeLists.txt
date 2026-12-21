find_package(Qt6 REQUIRED COMPONENTS Core Test Gui)

qt6_add_executable(colorsconfig_test test_colorsconfig.cpp)

target_compile_definitions(
  colorsconfig_test
  PRIVATE TEST_DATA_DIR="${CMAKE_SOURCE_DIR}/tests/_data"
)

add_test(NAME colorsconfig COMMAND colorsconfig_test)

target_link_libraries(
  colorsconfig_test
  PRIVATE Qt6::Core Qt6::Gui Qt6::Test nightshell_configs
)
