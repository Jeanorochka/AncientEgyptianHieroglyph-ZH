cmake_minimum_required(VERSION 3.21)
project(Sesh VERSION 2.0.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)
if(MSVC)
    add_compile_options(/utf-8 /permissive-)
endif()
find_package(Qt6 6.8 REQUIRED COMPONENTS Core Gui Qml Quick QuickControls2)
include(CTest)

add_library(lexicon STATIC src/Engine.cpp src/Grammar.cpp src/Engine.h)
target_include_directories(lexicon PUBLIC src)
target_link_libraries(lexicon PUBLIC Qt6::Core Qt6::Gui)

function(add_dictionary target)
    qt_add_resources(${target} dictionary PREFIX "/" FILES
        data/lexicon.tsv data/supplement.tsv data/signs.tsv
        assets/TSCharacters.txt assets/TSPhrases.txt)
endfunction()

qt_add_executable(Sesh WIN32 MACOSX_BUNDLE src/main.cpp)
set_target_properties(Sesh PROPERTIES
    MACOSX_BUNDLE_GUI_IDENTIFIER "com.jeanorochka.sesh"
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION}
)
if(WIN32)
    target_include_directories(Sesh PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/assets")
    target_sources(Sesh PRIVATE assets/sesh.rc)
endif()
target_link_libraries(Sesh PRIVATE lexicon Qt6::Quick Qt6::Qml Qt6::QuickControls2)
target_compile_definitions(Sesh PRIVATE SESH_VERSION="${PROJECT_VERSION}")
add_dictionary(Sesh)
qt_add_resources(Sesh frontend PREFIX "/" FILES
    ui/Main.qml assets/sesh.png assets/NotoSansEgyptianHieroglyphs-Regular.ttf assets/SeshSC.otf)
if(BUILD_TESTING)
    add_executable(engine_tests tests/test.cpp)
    target_link_libraries(engine_tests PRIVATE lexicon)
    add_dictionary(engine_tests)
    add_test(NAME grammar-and-lexicon COMMAND engine_tests)
    add_test(NAME qml-startup COMMAND Sesh --smoke-test)
    set_tests_properties(qml-startup PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen;QT_QUICK_BACKEND=software")
endif()
