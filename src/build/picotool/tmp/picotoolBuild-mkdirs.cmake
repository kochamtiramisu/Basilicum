# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

file(MAKE_DIRECTORY
  "C:/Users/user/Documents/AGH/SYSTEMY MIKROPROC/Basilicum/src/build/_deps/picotool-src"
  "C:/Users/user/Documents/AGH/SYSTEMY MIKROPROC/Basilicum/src/build/_deps/picotool-build"
  "C:/Users/user/Documents/AGH/SYSTEMY MIKROPROC/Basilicum/src/build/_deps"
  "C:/Users/user/Documents/AGH/SYSTEMY MIKROPROC/Basilicum/src/build/picotool/tmp"
  "C:/Users/user/Documents/AGH/SYSTEMY MIKROPROC/Basilicum/src/build/picotool/src/picotoolBuild-stamp"
  "C:/Users/user/Documents/AGH/SYSTEMY MIKROPROC/Basilicum/src/build/picotool/src"
  "C:/Users/user/Documents/AGH/SYSTEMY MIKROPROC/Basilicum/src/build/picotool/src/picotoolBuild-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "C:/Users/user/Documents/AGH/SYSTEMY MIKROPROC/Basilicum/src/build/picotool/src/picotoolBuild-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "C:/Users/user/Documents/AGH/SYSTEMY MIKROPROC/Basilicum/src/build/picotool/src/picotoolBuild-stamp${cfgdir}") # cfgdir has leading slash
endif()
