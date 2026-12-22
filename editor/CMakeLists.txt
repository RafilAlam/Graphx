add_executable(Editor src/editor.cpp)
target_include_directories(Editor PRIVATE include)
target_link_options(Editor PRIVATE
    -static
    -static-libgcc
    -static-libstdc++
)
target_link_libraries(Editor PRIVATE Graphx)