# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Release")
  file(REMOVE_RECURSE
  "CMakeFiles\\OopCourseProjectQt_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\OopCourseProjectQt_autogen.dir\\ParseCache.txt"
  "OopCourseProjectQt_autogen"
  )
endif()
