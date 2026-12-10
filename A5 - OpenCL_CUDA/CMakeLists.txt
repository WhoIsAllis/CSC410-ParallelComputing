cmake_minimum_required(VERSION 3.18)
project(A5Sobel LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(A5_OPENCL "Build the OpenCL version" ON)
option(A5_CUDA "Build the CUDA version" ON)

add_library(sobel_image STATIC sobel_image.cpp)
target_include_directories(sobel_image SYSTEM PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../Midterm")

if(A5_OPENCL)
    find_package(OpenCL 1.2 REQUIRED)
    # Embed the kernel so the executable can run from any working directory.
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS sobel.cl)
    file(READ "${CMAKE_CURRENT_SOURCE_DIR}/sobel.cl" sobelKernel)
    file(GENERATE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/sobel_kernel.h" CONTENT "static const char *const sobelSource = R\"SOBEL(\n${sobelKernel})SOBEL\";\n")
    add_executable(sobel_opencl sobel_opencl.cpp)
    target_include_directories(sobel_opencl PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
    target_link_libraries(sobel_opencl PRIVATE sobel_image OpenCL::OpenCL)
endif()

if(A5_CUDA)
    enable_language(CUDA)
    add_executable(sobel_cuda sobel_cuda.cu)
    set_target_properties(sobel_cuda PROPERTIES CUDA_STANDARD 11 CUDA_STANDARD_REQUIRED ON)
    target_link_libraries(sobel_cuda PRIVATE sobel_image)
endif()
