cmake_minimum_required(VERSION 3.16)
project(Categorizer VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt5 REQUIRED COMPONENTS Widgets Test)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)



set(SOURCES
    main.cpp
    QtAddEditCategory.cpp
    QtClassifierSSKA.cpp
	KeyEnterReceiver.cpp
	QtDataSource.cpp
	stdafx.cpp
	QtCsvFileReader.cpp
	QtClassifcatorSSKA.rc
)

set(HEADERS
    KeyEnterReceiver.h
	QtAddEditCategory.h
	QtClassifierSSKA.h
	QtCsvFileReader.h
	QtDataSource.h	
	stdafx.h
	resource.h
)

set(UIS
    QtAddEditCategory.ui
	QtClassifierSSKA.ui
)

set(RESOURCES
	QtClassifierSSKA.qrc
)

# Visual Studio filters
source_group("Source Files" FILES ${SOURCES})
source_group("Header Files" FILES ${HEADERS})
source_group("UI Files" FILES ${UIS})
source_group("Resource Files" FILES ${RESOURCES})



add_executable(Categorizer
	IconSSKAsmall.ico
	${HEADERS} ${SOURCES} ${RESOURCES} ${UIS}
)

target_link_libraries(Categorizer Qt5::Widgets)
target_compile_options(Categorizer PRIVATE /MP)

# ---------- Qt Deployment ----------
# Get Qt installation directory from imported targets
get_target_property(QMAKE_EXECUTABLE Qt5::qmake IMPORTED_LOCATION)
get_filename_component(QT_BIN_DIR "${QMAKE_EXECUTABLE}" DIRECTORY)

# Find windeployqt executable
find_program(WINDEPLOYQT_EXECUTABLE
    NAMES windeployqt
    HINTS "${QT_BIN_DIR}"
    DOC "Path to windeployqt executable"
)

if(NOT WINDEPLOYQT_EXECUTABLE)
    message(WARNING "windeployqt not found. Qt DLLs must be deployed manually.")
else()
    # Deploy Qt dependencies automatically after build
    # windeployqt automatically detects Debug/Release and copies all required DLLs and plugins
    add_custom_command(TARGET Categorizer POST_BUILD
        COMMAND "${WINDEPLOYQT_EXECUTABLE}"
                --verbose 1
                "$<TARGET_FILE:Categorizer>"
        COMMENT "Deploying Qt dependencies with windeployqt"
    )
endif()

# ---------- Tests ----------
add_subdirectory(tests)