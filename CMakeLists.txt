cmake_minimum_required(VERSION 3.20)
project(BeatImgui VERSION 0.1.0 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

include(FetchContent)

# ============================================================================
# Dependencies
# ============================================================================

# SDL2
FetchContent_Declare(
    SDL2
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG release-2.30.0
    GIT_SHALLOW TRUE
)
set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_TEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(SDL2)

# Dear ImGui
FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.91.6
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(imgui)

# ImGuiColorTextEdit
FetchContent_Declare(
    imgui_color_text_edit
    GIT_REPOSITORY https://github.com/BalazsJako/ImGuiColorTextEdit.git
    GIT_TAG master
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(imgui_color_text_edit)

# Native File Dialog Extended
FetchContent_Declare(
    nfd
    GIT_REPOSITORY https://github.com/btzy/nativefiledialog-extended.git
    GIT_TAG v1.2.1
    GIT_SHALLOW TRUE
)
set(NFD_BUILD_TESTS OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(nfd)

# pugixml (for FDX import/export)
FetchContent_Declare(
    pugixml
    GIT_REPOSITORY https://github.com/zeux/pugixml.git
    GIT_TAG v1.14
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(pugixml)

# ============================================================================
# ImGui library with SDL2+OpenGL3 backend
# ============================================================================

add_library(imgui_sdl2_opengl3 STATIC
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_demo.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_sdl2.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
)

target_include_directories(imgui_sdl2_opengl3 PUBLIC
    ${imgui_SOURCE_DIR}
    ${imgui_SOURCE_DIR}/backends
)

target_link_libraries(imgui_sdl2_opengl3 PUBLIC
    SDL2::SDL2-static
)

# Platform-specific OpenGL linking
if(WIN32)
    target_link_libraries(imgui_sdl2_opengl3 PUBLIC opengl32)
elseif(APPLE)
    find_package(OpenGL REQUIRED)
    target_link_libraries(imgui_sdl2_opengl3 PUBLIC OpenGL::GL)
else()
    find_package(OpenGL REQUIRED)
    target_link_libraries(imgui_sdl2_opengl3 PUBLIC OpenGL::GL)
endif()

# ============================================================================
# ImGuiColorTextEdit library
# ============================================================================

add_library(imgui_text_edit STATIC
    ${imgui_color_text_edit_SOURCE_DIR}/TextEditor.cpp
)

target_include_directories(imgui_text_edit PUBLIC
    ${imgui_color_text_edit_SOURCE_DIR}
)

target_link_libraries(imgui_text_edit PUBLIC
    imgui_sdl2_opengl3
)

# ============================================================================
# Beat Parser Library
# ============================================================================

add_library(beat_parser STATIC
    src/parser/LineType.cpp
    src/parser/Line.cpp
    src/parser/OutlineScene.cpp
    src/parser/FountainParser.cpp
    src/parser/FountainRegexes.cpp
)

target_include_directories(beat_parser PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(beat_parser PUBLIC
    pugixml::pugixml
)

# ============================================================================
# Beat Theme Library
# ============================================================================

add_library(beat_theme STATIC
    src/theme/ThemeManager.cpp
)

target_include_directories(beat_theme PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(beat_theme PUBLIC
    imgui_sdl2_opengl3
    imgui_text_edit
)

# ============================================================================
# Beat Document Library
# ============================================================================

add_library(beat_document STATIC
    src/document/Document.cpp
    src/document/DocumentSettings.cpp
)

target_include_directories(beat_document PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(beat_document PUBLIC
    beat_parser
    nfd
)

# ============================================================================
# Main Application
# ============================================================================

add_executable(beat-imgui
    src/main.cpp
    src/app/Application.cpp
    src/app/EditorWindow.cpp
)

target_include_directories(beat-imgui PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(beat-imgui PRIVATE
    imgui_sdl2_opengl3
    imgui_text_edit
    beat_parser
    beat_theme
    beat_document
    nfd
    pugixml::pugixml
)

# Copy assets to build directory
add_custom_command(TARGET beat-imgui POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_CURRENT_SOURCE_DIR}/assets
    ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/assets
)

# ============================================================================
# Platform-specific settings
# ============================================================================

if(WIN32)
    # Hide console window in release builds
    set_target_properties(beat-imgui PROPERTIES
        WIN32_EXECUTABLE $<CONFIG:Release>
    )
    target_link_libraries(beat-imgui PRIVATE SDL2::SDL2main)
endif()

if(APPLE)
    set_target_properties(beat-imgui PROPERTIES
        MACOSX_BUNDLE TRUE
        MACOSX_BUNDLE_GUI_IDENTIFIER "fi.beat-app.beat-imgui"
        MACOSX_BUNDLE_BUNDLE_NAME "Beat"
        MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
        MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION}
    )
endif()
