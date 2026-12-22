# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

file(MAKE_DIRECTORY
  "C:/Users/user/Documents/AGH/SYSTEMY MIKROPROC/Basilicum/src/pico-sdk/tools/pioasm"
  "C:/Users/user/Documents/AGH/SYSTEMY MIKROPROC/Basilicum/src/build/pioasm"
  "C:/Users/user/Documents/AGH/SYSTEMY MIKROPROC/Basilicum/src/build/pioasm-install"
  "C:/Users/user/Documents/AGH/SYSTEMY MIKROPROC/Basilicum/src/build/pico-sdk/src/rp2_common/pico_status_led/pioasm/tmp"
  "C:/Users/user/Documents/AGH/SYSTEMY MIKROPROC/Basilicum/src/build/pico-sdk/src/rp2_common/pico_status_led/pioasm/src/pioasmBuild-stamp"
  "C:/Users/user/Documents/AGH/SYSTEMY MIKROPROC/Basilicum/src/build/pico-sdk/src/rp2_common/pico_status_led/pioasm/src"
  "C:/Users/user/Documents/AGH/SYSTEMY MIKROPROC/Basilicum/src/build/pico-sdk/src/rp2_common/pico_status_led/pioasm/src/pioasmBuild-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "C:/Users/user/Documents/AGH/SYSTEMY MIKROPROC/Basilicum/src/build/pico-sdk/src/rp2_common/pico_status_led/pioasm/src/pioasmBuild-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "C:/Users/user/Documents/AGH/SYSTEMY MIKROPROC/Basilicum/src/build/pico-sdk/src/rp2_common/pico_status_led/pioasm/src/pioasmBuild-stamp${cfgdir}") # cfgdir has leading slash
endif()
