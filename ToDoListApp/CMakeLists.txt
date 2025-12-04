cmake_minimum_required(VERSION 3.16)

project(ToDoListApp VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

set(PROJECT_SOURCES
        main.cpp
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(ToDoListApp
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}

        # --- RECURSOS / UI ---
        Images.qrc
        signindialogue.h signindialogue.cpp signindialogue.ui

        # --- LÓGICA EXISTENTE ---
        task.h task.cpp
        user.h user.cpp

        # --- NUEVOS: TASKLIST ---
        tasklist.h
        tasklist.cpp

        # --- WRAPPER PARA TASK ---
        compat/Task.h
        authmanager.h authmanager.cpp
        addtaskdialogue.h addtaskdialogue.cpp addtaskdialogue.ui
    )
else()
    if(ANDROID)
        add_library(ToDoListApp SHARED
            ${PROJECT_SOURCES}
        )
    else()
        add_executable(ToDoListApp
            ${PROJECT_SOURCES}
        )
    endif()
endif()

# --- LINK DE QT ---
target_link_libraries(ToDoListApp PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

# --- IMPORTANTE: INCLUDE DE LA CARPETA COMPAT ---
target_include_directories(ToDoListApp PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/compat
)

# --- AJUSTES DE BUNDLE / INSTALACIÓN (DEFAULT) ---
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.ToDoListApp)
endif()

set_target_properties(ToDoListApp PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS ToDoListApp
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(ToDoListApp)
endif()
