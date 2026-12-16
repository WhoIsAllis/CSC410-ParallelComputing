CSC 410 - Final Project: CNC Milling Simulator
---------------------------------------------------------------------

Build:

  if not exist build mkdir build
  cl /O2 /EHsc /Fo:build\seq.obj /Fe:build\sequential.exe src\sequential.cpp
  cl /O2 /EHsc /openmp /Fo:build\omp.obj /Fe:build\openmp.exe src\openmp.cpp
  nvcc -O2 -o build\cuda.exe src\cuda.cu

Run and Validate:

  .\build\sequential.exe 1024 5 5
  .\build\openmp.exe 1024 5 8 5
  .\build\cuda.exe 1024 5 16 5

These commands run 5 trials on a 1024 x 1024 grid with a stepover of 5.
OpenMP uses 8 threads and CUDA uses 16 x 16 thread blocks.

All three should remove 20,000 cubic units. 
OpenMP and CUDA should each report 0 cells different from sequential.
