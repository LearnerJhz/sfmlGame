cmake_minimum_required(VERSION 3.10)

project(SFMLPoker)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 设置 SFML 的路径，相对于 CMakeLists.txt 所在目录
set(SFML_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../SFML-2.5.1/lib/cmake/SFML" CACHE PATH "Path to SFML")
find_package(SFML 2.5 REQUIRED COMPONENTS graphics window system)

# Core 模块
set(CORE_SRC
    src/Core/Card.cpp
    src/Core/Card.h
    src/Core/Deck.cpp
    src/Core/Deck.h
    src/Core/Game.cpp
    src/Core/Game.h
    src/Core/PlayerBase.cpp
    src/Core/PlayerBase.h
    src/Core/Table.cpp
    src/Core/Table.h
    src/Core/AIPlayer.cpp
    src/Core/AIPlayer.h
    src/Core/AIScheduler.cpp
    src/Core/AIScheduler.h
    src/Core/HumanPlayer.cpp
    src/Core/HumanPlayer.h
)

# GUI 模块
set(GUI_SRC
    src/GUI/Button.cpp
    src/GUI/Button.h
    src/GUI/GUI.cpp
    src/GUI/GUI.h
)

# Utils 模块
set(UTILS_SRC
    src/Utils/CardUtils.cpp
    src/Utils/CardUtils.h
    src/Utils/Tracker.h
    src/Utils/RoundMgr.h
    src/Utils/GameClock.h
    src/Utils/EventBus.h
    src/Utils/ConfigGUI.h
)

# Animation 模块
set(ANIMATION_SRC
    src/Animation/AnimationBase.h
    src/Animation/AnimationManager.h
    src/Animation/FadeAnimation.h
    src/Animation/GUIAnimation.h
    src/Animation/ParticleAnimation.h
    src/Animation/TextFadeOutAnimation.h
    src/Animation/TitleAnimation.h
)


# Scene 模块
set(SCENE_SRC
    src/Scenes/Scene.h
)

# Logger
set(LOGGER_SRC
    src/Logger/Logger.h
)

# 主程序
set(MAIN_SRC
    src/main.cpp
)

# 最终加起来
add_executable(TechDemo
    ${MAIN_SRC}
    ${CORE_SRC}
    ${GUI_SRC}
    ${UTILS_SRC}
    ${ANIMATION_SRC}
    ${SCENE_SRC}
    ${LOGGER_SRC}
)

target_link_libraries(TechDemo sfml-graphics sfml-window sfml-system)