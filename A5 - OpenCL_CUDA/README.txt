CSC 410 - Assignment 5: Sobel Edge Detection
----------------------------------------------------------------------------------------------------------------------------------------------

Build 

  $bin = Join-Path $PWD.Path 'build'
  cmake -S . -B build/cmake -DCMAKE_BUILD_TYPE=Release "-DCMAKE_RUNTIME_OUTPUT_DIRECTORY=$bin" "-DCMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE=$bin"
  cmake --build build/cmake --config Release
  gcc -O2 ../Midterm/sobel.c -o ./build/sobel_sequential.exe -lm

Run and Validate:

  Push-Location .\build
  $image = '..\..\Midterm\NGGYU.jpg'
  .\sobel_sequential.exe $image
  .\sobel_opencl.exe $image
  .\sobel_cuda.exe $image
  Get-FileHash output_sobel_sequential.bmp,output_sobel_opencl.bmp,output_sobel_cuda.bmp
  Pop-Location
