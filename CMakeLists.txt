cmake_minimum_required(VERSION 3.25)
project(UINCampus
VERSION 0.1.0
DESCRIPTION "Systeme de gestion academique de l'UIN"
LANGUAGES CXX)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
option(UIN_ACTIVER_SANITIZERS "Activer AddressSanitizer et UBSan" OFF)
# ---------------------------------------------------------------
# Options communes a toutes les cibles
# ---------------------------------------------------------------
add_library(uincampus_options INTERFACE)
target_compile_features(uincampus_options INTERFACE cxx_std_23)
if(MSVC)
target_compile_options(uincampus_options INTERFACE /W4 /permissive-)
else()
target_compile_options(uincampus_options INTERFACE
-Wall -Wextra -Wpedantic -Wshadow -Wconversion)
endif()
if(UIN_ACTIVER_SANITIZERS AND NOT MSVC)
target_compile_options(uincampus_options INTERFACE
-fsanitize=address,undefined -fno-omit-frame-pointer)
target_link_options(uincampus_options INTERFACE
-fsanitize=address,undefined)
endif()
#---------------------------------------------------------------
# Bibliotheque metier
# ---------------------------------------------------------------
add_library(uincampus_core
src/version.cpp
src/regles.cpp
src/saisie.cpp
src/calculs.cpp
src/note.cpp
src/ue.cpp
src/etudiant.cpp
src/personne.cpp
src/enseignant.cpp
src/administratif.cpp
src/evaluation.cpp
src/residences/GestionResidence.cpp
src/residences/Incident.cpp
src/residences/Loyer.cpp
src/residences/Persistence.cpp
src/residences/PolitiqueAttribution.cpp
src/residences/Rapports.cpp
src/residences/Attribution.cpp
src/residences/Batiment.cpp
src/residences/Date.cpp
src/residences/DemandeLogement.cpp
src/residences/EtatDesLieux.cpp
src/residences/ListeAttente.cpp
src/residences/Sejour.cpp
src/residences/Residence.cpp
src/residences/Chambre.cpp)
target_include_directories(uincampus_core PUBLIC ${PROJECT_SOURCE_DIR}/include)
target_compile_definitions(uincampus_core PRIVATE UIN_VERSION="${PROJECT_VERSION}")
target_link_libraries(uincampus_core PRIVATE uincampus_options)
# ---------------------------------------------------------------
# Application
# ---------------------------------------------------------------
add_executable(uin-campus app/residences/main.cpp)
target_link_libraries(uin-campus PRIVATE uincampus_core uincampus_options)
enable_testing()
foreach(nom attribution chambre liste_attente sejour)
add_executable(test_${nom} tests/residences/test_${nom}.cpp)
target_link_libraries(test_${nom} PRIVATE uincampus_core uincampus_options)
add_test(NAME ${nom} COMMAND test_${nom})
endforeach()
