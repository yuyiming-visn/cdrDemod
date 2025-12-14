cmake_minimum_required(VERSION 3.14)

list(INSERT CMAKE_MODULE_PATH 0 "${CMAKE_CURRENT_SOURCE_DIR}/cmake/Modules")

project(
    cdrRelease 
    VERSION 0.1.2 
    LANGUAGES C)
  
if(CMAKE_PROJECT_NAME STREQUAL PROJECT_NAME)

    if(CMAKE_BUILD_TYPE STREQUAL "")
		set(CMAKE_BUILD_TYPE "Release" CACHE STRING "Choose the type of build, options are: Debug Release RelWithDebInfo MinSizeRel." FORCE)
    endif()
	message(STATUS "CMAKE_BUILD_TYPE: ${CMAKE_BUILD_TYPE}")

    if(NOT DEFINED BUILD_SHARED_LIBS)
		set(BUILD_SHARED_LIBS ON CACHE BOOL "enable building of shared libraries instead of static ones" FORCE)
    endif()
	message(STATUS "BUILD_SHARED_LIBS: ${BUILD_SHARED_LIBS}")
	
    if(NOT DEFINED CMAKE_POSITION_INDEPENDENT_CODE)
        set(CMAKE_POSITION_INDEPENDENT_CODE ON CACHE BOOL "enable position independent code" FORCE)
    endif()
    message(STATUS "CMAKE_POSITION_INDEPENDENT_CODE: ${CMAKE_POSITION_INDEPENDENT_CODE}")

	
    message(STATUS "CMAKE_INSTALL_PREFIX: ${CMAKE_INSTALL_PREFIX}")	
	
	if(DEFINED customer_complier)  
		set(CMAKE_C_COMPILER ${customer_complier})  
		set(CMAKE_CXX_COMPILER ${customer_complier}) 
	endif()

	include(CTest)
    message(STATUS "BUILD_TESTING: ${BUILD_TESTING}")
endif()

include(GNUInstallDirs)
include(cdrReleaseTargetProperties)

set(cdrRelease_target_name ${PROJECT_NAME})
set(cdrRelease_name_space ${PROJECT_NAME})
message(STATUS "${cdrRelease_target_name}")


configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/config.h.in"
    "${CMAKE_CURRENT_BINARY_DIR}/config.h"
)

set(VERSION_RC "${CMAKE_CURRENT_BINARY_DIR}/version.rc")
configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/version.rc.in"
    ${VERSION_RC}
    @ONLY
)

add_library(${cdrRelease_target_name}                
                CDRDemod/src/cdrUtility.c
                CDRDemod/src/cdrFFTW.c
                CDRDemod/src/cdrIQFilter.c
                CDRDemod/src/cdrIQFilterConst.c
                CDRDemod/src/cdrInterleave.c
                CDRDemod/src/cdrLDPC_1_4.c
                CDRDemod/src/cdrLDPC_1_3.c
                CDRDemod/src/cdrLDPC_1_2.c
                CDRDemod/src/cdrLDPC_3_4.c
                CDRDemod/src/cdrLDPCCodec.c
                CDRDemod/src/cdrModulation.c
                CDRDemod/src/cdrModulationConst.c
                CDRDemod/src/cdrScramble.c
                CDRDemod/src/cdrViterbiCodec.c
                CDRDemod/src/cdrPilot.c
                CDRDemod/src/cdrOfdmConst.c
                CDRDemod/src/cdrOFDMDemod.c
                CDRDemod/src/cdrOfdmSymbol.c
                CDRDemod/src/cdrDiscretePilot.c
                CDRDemod/src/cdrTimeSync.c
                CDRDemod/src/cdrMSDS.c
                CDRDemod/src/cdrSDIS.c
                CDRDemod/src/cdrSuperFrame.c
                CDRDemod/src/cdrSysInfo.c
                CDRDemod/src/cdrDeMultiplexMSDS.c
                CDRDemod/src/cdrDeMultiplexSDIS.c
                CDRDemod/src/cdrDemodCore.c
                
                DRADecoder/src/draConst.c
                DRADecoder/src/draMDCT.c
                DRADecoder/src/draFrame.c
                DRADecoder/src/draDecoder.c
                DRADecoder/src/draConstGen.c
                DRADecoder/src/draUtility.c 
                DRADecoder/src/Huffmanbook.c

                DRADecoder/src/wavFile.c

                )
add_library("${cdrRelease_name_space}::${cdrRelease_target_name}" ALIAS ${cdrRelease_target_name})
  
target_include_directories(${cdrRelease_target_name}
    PUBLIC
        $<INSTALL_INTERFACE:include>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/CDRDemod/include>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/DRADecoder/include>
        ${CMAKE_CURRENT_BINARY_DIR}
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/CDRDemod/src
        ${CMAKE_CURRENT_SOURCE_DIR}/DRADecoder/src
        ${CMAKE_CURRENT_SOURCE_DIR}/libs/fftw
        ${CMAKE_CURRENT_SOURCE_DIR}/libs/liquid-dsp
) 

get_target_property(INCLUDE_DIRS ${cdrRelease_target_name} INCLUDE_DIRECTORIES)
message(STATUS "Include:")
foreach(DIR ${INCLUDE_DIRS})
    message(STATUS "  - ${DIR}")
endforeach()



if(WIN32)
    find_library(FFTW_LIBRARY
        NAMES libfftw3f-3         
        PATHS ${CMAKE_CURRENT_SOURCE_DIR}/libs/fftw
        REQUIRED
    )
elseif(UNIX)
    find_library(FFTW_LIBRARY
        NAMES fftw3f libfftw3f                 
        PATHS 
            ${CMAKE_CURRENT_SOURCE_DIR}/libs/fftw            
            /usr/lib/x86_64-linux-gnu                    
            /usr/local/lib                           
        REQUIRED
    )
endif()
message(STATUS "Found FFTW library: ${FFTW_LIBRARY}")
target_link_libraries(${cdrRelease_target_name}
    PUBLIC 
        ${FFTW_LIBRARY}
)

if(WIN32)
    find_library(LIQUID_LIBRARY
        NAMES libLiquid.dll.a
        PATHS ${CMAKE_CURRENT_SOURCE_DIR}/libs/liquid-dsp
    )
elseif(UNIX)
    find_library(LIQUID_LIBRARY
        NAMES liquid libliquid                 
        PATHS 
            ${CMAKE_CURRENT_SOURCE_DIR}/libs/liquid-dsp          
            /usr/lib/x86_64-linux-gnu                      
            /usr/local/lib                                  
    )
endif()
message(STATUS "Found liquid-dsp library: ${LIQUID_LIBRARY}")



if(LIQUID_LIBRARY)
    message(STATUS "Found liquid-dsp library: ${LIQUID_LIBRARY}")
    target_link_libraries(${cdrRelease_target_name}
        PUBLIC 
            ${LIQUID_LIBRARY}    
    )
    target_compile_definitions(${cdrRelease_target_name}
        PRIVATE 
            HAVE_LIQUID_DSP          
    )
else()
    message(WARNING "liquid-dsp library not found! Some features may be disabled.")
    target_compile_definitions(${cdrRelease_target_name}
        PRIVATE 
            NO_LIQUID_DSP
    )
endif()

target_compile_features   (${cdrRelease_target_name} PRIVATE ${project_compile_features})
target_compile_definitions(${cdrRelease_target_name} PRIVATE ${project_compile_definitions})
target_compile_options    (${cdrRelease_target_name} 
    PRIVATE 
        ${project_c_flags}
        $<$<CONFIG:RELEASE>:        ${project_compile_options_release}>
        $<$<CONFIG:RELWITHDEBINFO>: ${project_compile_options_release}>
)

if(WIN32)
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -m32")
    message(STATUS "Building on Windows: x86")
elseif(UNIX)
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -m64")
    message(STATUS "Building on Linux: x86_64")
endif()

add_custom_command(
    TARGET ${cdrRelease_target_name} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E echo "Target directory: $<TARGET_FILE_DIR:${cdrRelease_target_name}>"
)

add_custom_command(
    TARGET ${cdrRelease_target_name} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E echo "Target name: $<TARGET_FILE_NAME:${cdrRelease_target_name}>"
)

if(BUILD_TESTING AND "${CMAKE_SOURCE_DIR}" STREQUAL "${CMAKE_CURRENT_SOURCE_DIR}")
    add_subdirectory(tests)
endif()

export(TARGETS ${cdrRelease_target_name} NAMESPACE ${cdrRelease_name_space} FILE cdrRelease.cmake)