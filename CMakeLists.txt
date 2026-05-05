cmake_minimum_required(VERSION 3.19)
project(NKTI-FIN LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(NKTI-FIN
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    quizpage.cpp
    resultpage.cpp
    quizpage.h
    resultpage.h
)

target_link_libraries(NKTI-FIN
    PRIVATE
        Qt::Core
        Qt::Widgets
)

qt_add_resources(NKTI-FIN "app_resources"
    PREFIX "/"
    FILES
        questions.txt
        personality_images/ENFJ.jpg
        personality_images/ENFP.jpg
        personality_images/ENTJ.jpg
        personality_images/ENTP.jpg
        personality_images/ESFJ.jpg
        personality_images/ESFP.jpg
        personality_images/ESTJ.jpg
        personality_images/ESTP.jpg
        personality_images/INFJ1.jpg
        personality_images/INFJ2.jpg
        personality_images/INFP.jpg
        personality_images/INTJ.jpg
        personality_images/INTP.jpg
        personality_images/ISFJ.jpg
        personality_images/ISFP.jpg
        personality_images/ISTJ.jpg
        personality_images/ISTP.jpg
        personality_images/UNKNOWN.jpg
)

install(TARGETS NKTI-FIN
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET NKTI-FIN
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
