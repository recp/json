add_executable(json-quoted quoted.c)
target_link_libraries(json-quoted PRIVATE json)
add_test(NAME json-quoted COMMAND json-quoted)
