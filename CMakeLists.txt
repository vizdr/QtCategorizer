cmake_minimum_required(VERSION 3.16)
project(Categorizer VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(CMAKE_VERSION VERSION_LESS "3.7.0")
    set(CMAKE_INCLUDE_CURRENT_DIR ON)
endif()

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

set(GENERATED
	
)

set(RESOURCES
	QtClassifierSSKA.qrc
	
)

# Visual Studio filters
source_group("Source Files" FILES ${SOURCES})
source_group("Header Files" FILES ${HEADERS})
source_group("UI Files" FILES ${UIS})
source_group("Resource Files" FILES ${RESOURCES})
source_group("Generated Files" FILES ${GENERATED} )



# Debug DLLs (if they exist, often they don't: Qt5Cored.dll etc.)
set(QT_DLLS_DEBUG
    Qt5Cored.dll
    Qt5Guid.dll
    Qt5Widgetsd.dll
)

# Release DLLs
set(QT_DLLS_RELEASE
    Qt5Core.dll
    Qt5Gui.dll
    Qt5Widgets.dll
)

set(QT_DLLS
    Qt5Cored.dll
    Qt5Guid.dll
    Qt5Widgetsd.dll
)

# Qt installation path!
set(QT_BIN_DIR "C:/Qt/5.15.2/msvc2019_64/bin")
# Set the base Qt install path
set(QT_BASE "C:/Qt/5.15.2/msvc2019_64")
# Define Qt bin and plugin paths for both Debug and Release
set(QT_BIN_DEBUG    "${QT_BASE}/bin")  # If debug DLLs are in a different folder, adjust
set(QT_BIN_RELEASE  "${QT_BASE}/bin")
set(QT_PLUGIN_PATH  "${QT_BASE}/plugins/platforms")

# Helper macro to copy selected DLLs and qwindows plugin
function(copy_qt_dependencies TARGET CONFIG)
    if(${CONFIG} STREQUAL "Debug")
        set(QT_BIN "${QT_BIN_DEBUG}")
        set(QT_DLLS "${QT_DLLS_DEBUG}")
    else()
        set(QT_BIN "${QT_BIN_RELEASE}")
        set(QT_DLLS "${QT_DLLS_RELEASE}")
    endif()

    # Copy core Qt DLLs
    foreach(dll ${QT_DLLS})
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${QT_BIN}/${dll}"
                "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
            COMMENT "Copying ${dll} to output directory for ${CONFIG} build"
        )
    endforeach()

    # Ensure platforms folder exists
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory
                "$<TARGET_FILE_DIR:${PROJECT_NAME}>/platforms"
    )

    # Copy platform plugin (qwindows.dll)
	if(${CONFIG} STREQUAL "Debug")
		add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
			COMMAND ${CMAKE_COMMAND} -E copy_if_different
					"${QT_PLUGIN_PATH}/qwindowsd.dll"
					"$<TARGET_FILE_DIR:${PROJECT_NAME}>/platforms/"
			COMMENT "Copying qwindowsd.dll to platforms folder"
		)
	else()
		add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
			COMMAND ${CMAKE_COMMAND} -E copy_if_different
					"${QT_PLUGIN_PATH}/qwindows.dll"
					"$<TARGET_FILE_DIR:${PROJECT_NAME}>/platforms/"
			COMMENT "Copying qwindows.dll to platforms folder"
		)
	endif()
endfunction()


add_executable(Categorizer
	IconSSKAsmall.ico
	${HEADERS} ${SOURCES} ${GENERATED} ${RESOURCES} ${UIS} 
)

target_link_libraries(Categorizer Qt5::Widgets)

# Add post-build command to copy the DLLs

# Let universal copy of dlls
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
   COMMAND "C:/Qt/5.15.2/msvc2019_64/bin/windeployqt.exe"
           "$<TARGET_FILE:${PROJECT_NAME}>"
)


# Call for both configurations, redundant if windeployqt is called
if($<CONFIG> STREQUAL "Debug")
	copy_qt_dependencies(Categorizer Debug)
else()	
	copy_qt_dependencies(Categorizer Release)
endif()

# simple example for test cmake paths

# set(QT_DLL_DIR "C:/Qt/5.15.2/msvc2019_64/bin")
# foreach(dll ${QT_DLLS})
    # add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        # COMMAND ${CMAKE_COMMAND} -E copy_if_different
            # "${QT_DLL_DIR}\\${dll}"
            # "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
    # )
# endforeach()

# ---------- Tests ----------
add_subdirectory(tests)