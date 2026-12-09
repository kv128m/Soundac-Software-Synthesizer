cmake_minimum_required(VERSION 3.11) # FetchContent is available in 3.11+
project(soundac-synthesizer)

# Generate compile_commands.json
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_BUILD_TYPE Debug)

# Dependencies
set(RAYLIB_VERSION 6.0)
find_package(raylib ${RAYLIB_VERSION} QUIET) # QUIET or REQUIRED
if (NOT raylib_FOUND) # If there's none, fetch and build raylib
  include(FetchContent)
  FetchContent_Declare(
    raylib
    DOWNLOAD_EXTRACT_TIMESTAMP OFF
    URL https://github.com/raysan5/raylib/archive/refs/tags/${RAYLIB_VERSION}.tar.gz
  )
  FetchContent_GetProperties(raylib)
  if (NOT raylib_POPULATED) # Have we downloaded raylib yet?
    set(FETCHCONTENT_QUIET NO)
    FetchContent_MakeAvailable(raylib)
  endif()
endif()

FetchContent_Declare(
    rtmidi
    GIT_REPOSITORY https://github.com/thestk/rtmidi.git
    GIT_TAG 88de822e8ffcba28167e30d287671ccb64f88637
)

set(RTMIDI_BUILD_STATIC ON CACHE BOOL "" FORCE)
set(RTMIDI_BUILD_SHARED OFF CACHE BOOL "" FORCE)

# Only apply defaults on Linux (UNIX but not macOS)
if(UNIX AND NOT APPLE)
    # Default to ALSA ON and JACK OFF, but allow user override
    set(RTMIDI_API_ALSA ON CACHE BOOL "Enable ALSA backend")
    set(RTMIDI_API_JACK OFF CACHE BOOL "Enable JACK backend")
else()
    # Let RtMidi choose defaults on other systems
endif()

FetchContent_MakeAvailable(rtmidi)

set(imgui_SOURCE_DIR src/external/imgui)

add_library(imgui 
            ${imgui_SOURCE_DIR}/imgui.cpp
            ${imgui_SOURCE_DIR}/imgui_demo.cpp
            ${imgui_SOURCE_DIR}/imgui_draw.cpp
            ${imgui_SOURCE_DIR}/imgui_tables.cpp
            ${imgui_SOURCE_DIR}/imgui_widgets.cpp
        )

set(RLIMGUI_SOURCE_DIR src/external/rlImGui)

set(IMGUI_FILE_DIALOG src/external/ImGuiFileDialog/ImGuiFileDialog.cpp)

add_library(rlImGui ${RLIMGUI_SOURCE_DIR}/rlImGui.cpp)

include_directories(
    ${RLIMGUI_SOURCE_DIR}
    ${imgui_SOURCE_DIR}
    ${imgui_SOURCE_DIR}/backends
    ${raylib_SOURCE_DIR}
)

set(SOURCES src/main.cpp 
            src/MidiInput.cpp 
            src/Ui.cpp
            src/Note.cpp
            src/Oscillator.cpp
            src/Voice.cpp
            src/Synth.cpp
            src/Envelope.cpp
            src/OscillatorLFO.cpp
            src/SynthApplication.cpp
            src/effects/Delay.cpp
            src/effects/Filter.cpp
            src/effects/Reverb.cpp
            src/effects/Distortion.cpp
            ${RLIMGUI_SOURCE_DIR}/rlImGui.cpp
            src/external/imgui-knobs.cpp
            ${IMGUI_FILE_DIALOG}
        )
add_executable(${PROJECT_NAME} ${SOURCES}) 

#set(raylib_VERBOSE 1)
target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR} src/effects src/external src/external/ImGuiFileDialog)
target_include_directories(imgui PUBLIC src/external/imgui/ src/external/imgui/backends/)
target_include_directories(rlImGui PUBLIC ${raylib_SOURCE_DIR}/src)
target_link_libraries(${PROJECT_NAME} raylib imgui rlImGui rtmidi)

file(COPY resources DESTINATION ${CMAKE_BINARY_DIR})
