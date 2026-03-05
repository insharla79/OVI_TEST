cmake_minimum_required(VERSION 3.16)
project(OVI VERSION 5.20260210 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Qt 자동 처리 활성화 (MOC / UIC / RCC)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Qt 6.10.2 MinGW 경로 (설치 위치가 다르면 이 줄만 수정)
set(CMAKE_PREFIX_PATH "C:/Qt/6.10.2/mingw_64")

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Network)

# UI 파일 탐색 경로
set(CMAKE_AUTOUIC_SEARCH_PATHS
    ${CMAKE_SOURCE_DIR}/src/main
    ${CMAKE_SOURCE_DIR}/src/title
    ${CMAKE_SOURCE_DIR}/src/common
    ${CMAKE_SOURCE_DIR}/src/status
    ${CMAKE_SOURCE_DIR}/src/sub
    ${CMAKE_SOURCE_DIR}/src/popup
)

set(SOURCES
    main.cpp
    src/main/OVIWidget.cpp
    src/main/MainView.cpp
    src/title/TitleWidget.cpp
    src/common/DisplayWidget.cpp
    src/common/LogWidget.cpp
    src/status/StatusWidget.cpp
    src/sub/SubWidget.cpp
    src/sub/MenuWidget.cpp
    src/sub/CameraView.cpp
    src/sub/SimulatorView.cpp
    src/sub/CommView.cpp
    src/sub/InterlockView.cpp
    src/sub/SystemLogView.cpp
    src/sub/SettingsView.cpp
    src/popup/ExitPopup.cpp
    src/popup/HostConnPopup.cpp
)

set(HEADERS
    src/main/OVIWidget.h
    src/main/MainView.h
    src/title/TitleWidget.h
    src/common/DisplayWidget.h
    src/common/LogWidget.h
    src/status/StatusWidget.h
    src/sub/SubWidget.h
    src/sub/MenuWidget.h
    src/sub/CameraView.h
    src/sub/SimulatorView.h
    src/sub/CommView.h
    src/sub/InterlockView.h
    src/sub/SystemLogView.h
    src/sub/SettingsView.h
    src/popup/ExitPopup.h
    src/popup/HostConnPopup.h
)

set(UI_FILES
    src/main/OVIWidget.ui
    src/main/MainView.ui
    src/title/TitleWidget.ui
    src/common/DisplayWidget.ui
    src/common/LogWidget.ui
    src/status/StatusWidget.ui
    src/sub/SubWidget.ui
    src/sub/MenuWidget.ui
    src/sub/CameraView.ui
    src/sub/SimulatorView.ui
    src/sub/CommView.ui
    src/sub/InterlockView.ui
    src/sub/SystemLogView.ui
    src/sub/SettingsView.ui
    src/popup/ExitPopup.ui
    src/popup/HostConnPopup.ui
)

set(RESOURCES
    resources/resources.qrc
)

qt_add_executable(OVI WIN32
    ${SOURCES}
    ${HEADERS}
    ${UI_FILES}
    ${RESOURCES}
)

target_include_directories(OVI PRIVATE
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(OVI PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Network
)

# 빌드 후 Qt DLL 자동 배포 (windeployqt)
add_custom_command(TARGET OVI POST_BUILD
    COMMAND "C:/Qt/6.10.2/mingw_64/bin/windeployqt6.exe"
            --no-translations
            $<TARGET_FILE:OVI>
    COMMENT "Running windeployqt..."
)
