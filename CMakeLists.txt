cmake_minimum_required(VERSION 3.16)

project(scintillation_detector)

# -------------------------------------------------
# Find Geant4
# -------------------------------------------------
find_package(Geant4 REQUIRED ui_all vis_all)
include(${Geant4_USE_FILE})

# -------------------------------------------------
# Include directories
# -------------------------------------------------
include_directories(${PROJECT_SOURCE_DIR}/include)

# -------------------------------------------------
# Source files
# -------------------------------------------------
file(GLOB sources ${PROJECT_SOURCE_DIR}/src/*.cc)

# -------------------------------------------------
# Executable
# -------------------------------------------------
add_executable(scintillation ${sources})

# -------------------------------------------------
# Link Geant4
# -------------------------------------------------
target_link_libraries(scintillation ${Geant4_LIBRARIES})
