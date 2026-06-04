cmake_minimum_required(VERSION 3.20)
project(IE_UBB_AN_I_2025_2026_OOP_SEMINAR_6)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(.)

add_executable(IE_UBB_AN_I_2025_2026_OOP_SEMINAR_6
    main.cpp
    
    Domain/Transmission.h
    Domain/Transmission.cpp
    
    Repository/TransmissionRepository.h
    Repository/TransmissionRepository.cpp
    Repository/CSVRepository.h
    Repository/CSVRepository.cpp
    Repository/JSONRepository.h
    Repository/JSONRepository.cpp
    Repository/RepositoryFactory.h
    Repository/RepositoryFactory.cpp
    
    Command/UndoAction.h
    Command/UndoAdd.h
    Command/UndoAdd.cpp
    Command/UndoDelete.h
    Command/UndoDelete.cpp
    
    Service/TransmissionService.h
    Service/TransmissionService.cpp
    
    UI/ConsoleUI.h
    UI/ConsoleUI.cpp
)