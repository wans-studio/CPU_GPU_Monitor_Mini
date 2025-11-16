# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\CPU_GPU_Monitor_Mini_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\CPU_GPU_Monitor_Mini_autogen.dir\\ParseCache.txt"
  "CPU_GPU_Monitor_Mini_autogen"
  )
endif()
