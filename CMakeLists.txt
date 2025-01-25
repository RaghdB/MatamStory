cmake_minimum_required(VERSION 3.30)
project(mtm_hw4)

set(CMAKE_CXX_STANDARD 17)

include_directories(.)
include_directories(Events)
include_directories(Players)
include_directories(tests)


        add_executable(mtm_hw4
    Events/Event.h
    Players/Character.cpp
    Players/Character.h
    Players/Job.cpp
    Players/Job.h
    Players/Player.cpp
    Players/Player.h
    MatamStory.cpp
    MatamStory.h
    Utilities.cpp
    Utilities.h
    Events/Encounter.h
    Events/Encounter.cpp
    Events/SpecialEvent.cpp
    Events/SpecialEvent.h
    main.cpp)

#Cherry pick
add_executable(Test
        Players/Job.cpp
        Players/Job.h
        Players/Player.cpp
        Players/Player.h
        Players/Character.cpp
        Players/Character.h
        Events/Event.h
        Events/Encounter.h
        Events/Encounter.cpp
        Events/SpecialEvent.cpp
        Events/SpecialEvent.h
        MatamStory.cpp
        MatamStory.h
        Utilities.cpp
        Utilities.h
        testing.cpp)