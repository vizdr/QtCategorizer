
set(TEST_SOURCES
	tst_categorizer.cpp
	../QtDataSource.cpp
	../QtCsvFileReader.cpp
)

set(TEST_HEADERS
	../QtDataSource.h
	../QtCsvFileReader.h
)

# Visual Studio filters
source_group("Header Files" FILES ${TEST_HEADERS})
source_group("Source Files" FILES ${TEST_SOURCES})

add_executable(QtTestCategorizer
	${TEST_SOURCES}
)

target_include_directories(QtTestCategorizer PRIVATE ${CMAKE_SOURCE_DIR})

target_link_libraries(QtTestCategorizer
    PRIVATE 
	# Qt5::Core
    # Qt5::Gui
    Qt5::Test 
    Qt5::Widgets
)

enable_testing()

add_test(NAME QtTestCategorizer COMMAND QtTestCategorizer)


