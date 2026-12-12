cmake_minimum_required(VERSION 3.25)

project(RobotVoice VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(IPLUG2_DIR "${CMAKE_CURRENT_SOURCE_DIR}/modules/iPlug2" CACHE PATH "iPlug2 root directory")

include(${IPLUG2_DIR}/iPlug2.cmake)
find_package(iPlug2 REQUIRED)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/Source)

set(ROBOTVOICE_SOURCES
  Source/Plugin/RobotVoice.cpp
  Source/Plugin/RobotVoice.h
  Source/DSP/RobotVoiceProcessor.cpp
  Source/DSP/RobotVoiceProcessor.h
  Source/DSP/Oscillator.h
  Source/DSP/SmoothedValue.h
  Source/Parameters/ParameterIDs.h
  Source/UI/EditorLayout.cpp
  Source/UI/EditorLayout.h
)

iplug_add_plugin(RobotVoice
  SOURCES ${ROBOTVOICE_SOURCES}
  RESOURCES
    resources/fonts/Roboto-Regular.ttf
  FORMATS APP VST3 CLAP
)

option(ROBOTVOICE_BUILD_TESTS "Build the DSP test binary" ON)

if(ROBOTVOICE_BUILD_TESTS)
  enable_testing()
  add_executable(robotvoice-dsp-tests
    Tests/dsp_tests.cpp
    Source/DSP/RobotVoiceProcessor.cpp
  )
  target_include_directories(robotvoice-dsp-tests PRIVATE Source/DSP)
  add_test(NAME dsp COMMAND robotvoice-dsp-tests)
endif()
