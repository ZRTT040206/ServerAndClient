# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\sendServer_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\sendServer_autogen.dir\\ParseCache.txt"
  "sendServer_autogen"
  )
endif()
