#define CL_TARGET_OPENCL_VERSION 120
#ifdef __APPLE__
#include <OpenCL/opencl.h>
#else
#include <CL/cl.h>
#endif

#include "sobel_image.h"
#include "sobel_kernel.h"

#include <cstdio>
#include <cstdlib>
#include <vector>

static void check_cl(cl_int error, const char *operation)
{
    if (error != CL_SUCCESS) {
        std::fprintf(stderr, "%s failed (OpenCL error %d)\n", operation, error);
        std::exit(EXIT_FAILURE);
    }
}

static cl_device_id find_gpu()
{
    cl_uint count;
    check_cl(clGetPlatformIDs(0, nullptr, &count), "clGetPlatformIDs");
    std::vector<cl_platform_id> platforms(count);
    check_cl(clGetPlatformIDs(count, platforms.data(), nullptr), "clGetPlatformIDs");

    cl_device_id device;
    for (cl_platform_id platform : platforms) {
        if (clGetDeviceIDs(platform, CL_DEVICE_TYPE_GPU, 1, &device, nullptr) == CL_SUCCESS) {
            return device;
        }
    }
    std::fprintf(stderr, "No OpenCL GPU found!\n");
    std::exit(EXIT_FAILURE);
}

static void run_opencl(const unsigned char *input, unsigned char *output, int width, int height)
{
    const cl_device_id device = find_gpu();
    const size_t bytes = static_cast<size_t>(width) * height * 3;
    cl_int error;

    cl_context context = clCreateContext(nullptr, 1, &device, nullptr, nullptr, &error);
    check_cl(error, "clCreateContext");
    cl_command_queue queue = clCreateCommandQueue(context, device, 0, &error);
    check_cl(error, "clCreateCommandQueue");

    const char *source = sobelSource;
    cl_program program = clCreateProgramWithSource(context, 1, &source, nullptr, &error);
    check_cl(error, "clCreateProgramWithSource");
    check_cl(clBuildProgram(program, 1, &device, "-cl-std=CL1.2", nullptr, nullptr), "clBuildProgram");
    cl_kernel kernel = clCreateKernel(program, "sobel", &error);
    check_cl(error, "clCreateKernel");

    cl_mem dInput = clCreateBuffer(context, CL_MEM_READ_ONLY, bytes, nullptr, &error);
    check_cl(error, "clCreateBuffer (input)");
    cl_mem dOutput = clCreateBuffer(context, CL_MEM_WRITE_ONLY, bytes, nullptr, &error);
    check_cl(error, "clCreateBuffer (output)");
    check_cl(clEnqueueWriteBuffer(queue, dInput, CL_TRUE, 0, bytes, input, 0, nullptr, nullptr), "clEnqueueWriteBuffer");

    check_cl(clSetKernelArg(kernel, 0, sizeof(dInput), &dInput), "clSetKernelArg (input)");
    check_cl(clSetKernelArg(kernel, 1, sizeof(dOutput), &dOutput), "clSetKernelArg (output)");
    check_cl(clSetKernelArg(kernel, 2, sizeof(width), &width), "clSetKernelArg (width)");
    check_cl(clSetKernelArg(kernel, 3, sizeof(height), &height), "clSetKernelArg (height)");

    const size_t globalSize[] = {static_cast<size_t>(width), static_cast<size_t>(height)};
    check_cl(clEnqueueNDRangeKernel(queue, kernel, 2, nullptr, globalSize, nullptr, 0, nullptr, nullptr), "clEnqueueNDRangeKernel");
    check_cl(clEnqueueReadBuffer(queue, dOutput, CL_TRUE, 0, bytes, output, 0, nullptr, nullptr), "clEnqueueReadBuffer");

    clReleaseMemObject(dOutput);
    clReleaseMemObject(dInput);
    clReleaseKernel(kernel);
    clReleaseProgram(program);
    clReleaseCommandQueue(queue);
    clReleaseContext(context);
}

int main(int argc, char **argv)
{
    return run_sobel(argc, argv, "output_sobel_opencl.bmp", run_opencl);
}
