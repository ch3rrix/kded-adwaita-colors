# Backport of kde-gtk-config!146 ("theme libadwaita colours") to Plasma 6.8
# as a standalone kded6 module that lives in $HOME.

cmake_minimum_required(VERSION 3.22)
project(kded-adwaita-colors VERSION 0.1.0 LANGUAGES CXX)

find_package(ECM 6.0 REQUIRED NO_MODULE)
set(CMAKE_MODULE_PATH ${ECM_MODULE_PATH})

include(KDEInstallDirs)
include(KDECMakeSettings)
include(KDECompilerSettings NO_POLICY_SCOPE)

find_package(Qt6 6.6 REQUIRED COMPONENTS Core)
find_package(KF6 6.0 REQUIRED COMPONENTS CoreAddons Config DBusAddons)

find_program(SASSC_EXECUTABLE sassc REQUIRED)

# Upstream SCSS, compiled the same way kde-gtk-config does it, then embedded
# into the plugin as a Qt resource so no data file has to be installed.
set(ADWAITA_CSS "${CMAKE_CURRENT_BINARY_DIR}/adwaita_colors.css")
add_custom_command(
    OUTPUT "${ADWAITA_CSS}"
    COMMAND "${SASSC_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/css/adwaita_colors.scss" "${ADWAITA_CSS}"
    DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/css/adwaita_colors.scss"
    COMMENT "Compiling adwaita_colors.scss"
)

kcoreaddons_add_plugin(adwaitacolors
    SOURCES src/adwaitacolors.cpp src/adwaitacolors.h
    INSTALL_NAMESPACE "kf6/kded"
)

qt_add_resources(adwaitacolors "adwaitacolors_css"
    PREFIX "/adwaitacolors"
    BASE "${CMAKE_CURRENT_BINARY_DIR}"
    FILES "${ADWAITA_CSS}"
)

target_link_libraries(adwaitacolors PRIVATE
    Qt6::Core
    KF6::CoreAddons
    KF6::ConfigCore
    KF6::DBusAddons
)
