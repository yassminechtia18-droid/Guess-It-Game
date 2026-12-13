cmake_minimum_required(VERSION 3.20)
project(HangwomenIntelligent LANGUAGES C CXX)
# Runtime MSVC statique pour tous les composants, y compris Raylib.
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
if(WIN32)
 # Raylib 5.5 livree en source : aucun find_package ni telechargement.
 add_library(raylib STATIC
 third_party/raylib-source/src/raudio.c
 third_party/raylib-source/src/rcore.c
 third_party/raylib-source/src/rmodels.c
 third_party/raylib-source/src/rglfw.c
 third_party/raylib-source/src/rshapes.c
 third_party/raylib-source/src/rtext.c
 third_party/raylib-source/src/rtextures.c
 third_party/raylib-source/src/utils.c
 )
 target_include_directories(raylib PUBLIC third_party/raylib-source/src PRIVATE third_party/raylib-source/src/external/glfw/include)
 target_compile_definitions(raylib PRIVATE PLATFORM_DESKTOP GRAPHICS_API_OPENGL_33 _CRT_SECURE_NO_WARNINGS)
 set(RAY_SYSTEM opengl32 gdi32 winmm shell32 user32)
 if(MINGW)
  add_link_options(-static)
 endif()
else()
 find_package(raylib 5.5 REQUIRED)
endif()
file(GLOB CORE CONFIGURE_DEPENDS src/Joueur.cpp src/Mot.cpp src/Niveau.cpp src/Dictionnaire.cpp src/Partie.cpp src/Score.cpp)
add_library(logique ${CORE})
target_include_directories(logique PUBLIC include)
file(GLOB GUI CONFIGURE_DEPENDS src/Ecran*.cpp src/Jeu.cpp src/Interactif.cpp src/Dessinable.cpp src/Bouton.cpp src/Style.cpp)
add_library(interface_jeu ${GUI})
target_link_libraries(interface_jeu PUBLIC logique raylib ${RAY_SYSTEM})
add_executable(HangwomenIntelligent src/main.cpp)
target_link_libraries(HangwomenIntelligent PRIVATE interface_jeu)
add_executable(test_logique tests/logique.cpp)
target_link_libraries(test_logique PRIVATE logique)
add_executable(test_interface tests/interface.cpp)
target_link_libraries(test_interface PRIVATE interface_jeu)
enable_testing()
add_test(NAME logique COMMAND test_logique)
# Le test graphique requiert un bureau et OpenGL ; lancement explicite.

add_executable(test_polymorphisme tests/polymorphisme.cpp)
target_link_libraries(test_polymorphisme PRIVATE interface_jeu)
add_test(NAME polymorphisme COMMAND test_polymorphisme)

foreach(cible HangwomenIntelligent test_interface)
add_custom_command(TARGET ${cible} POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_CURRENT_SOURCE_DIR}/assets" "$<TARGET_FILE_DIR:${cible}>/assets")
endforeach()

add_executable(test_progression tests/progression.cpp)
target_link_libraries(test_progression PRIVATE interface_jeu)
add_test(NAME progression COMMAND test_progression)
