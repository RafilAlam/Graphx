add_executable(TransformDemo transformdemo.cpp)
target_include_directories(TransformDemo PRIVATE .)
target_link_options(TransformDemo PRIVATE
    -static
    -static-libgcc
    -static-libstdc++
)
target_link_libraries(TransformDemo PRIVATE Graphx)