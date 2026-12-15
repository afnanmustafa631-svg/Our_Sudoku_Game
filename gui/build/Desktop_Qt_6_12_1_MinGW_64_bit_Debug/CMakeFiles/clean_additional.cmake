# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\TicTacToeGUI_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\TicTacToeGUI_autogen.dir\\ParseCache.txt"
  "TicTacToeGUI_autogen"
  )
endif()
