#[[
 Copyright (C) 2022 The Android Open Source Project

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at

      http://www.apache.org/licenses/LICENSE-2.0

 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
#]]

cmake_minimum_required(VERSION 4.2.0)
project(HelloVulkan LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(AppLibrary)
find_package(game-activity REQUIRED CONFIG)

include(FetchContent)

FetchContent_Declare(
	glm
	GIT_REPOSITORY	https://github.com/g-truc/glm.git
	GIT_TAG 	0af55ccecd98d4e5a8d1fad7de25ba429d60e863 #refs/tags/1.0.1
)

FetchContent_MakeAvailable(glm)

add_app_library(hellovkjni SHARED
    vk_main.cpp
    minicam.cpp
)

target_compile_definitions(hellovkjni PRIVATE
    VK_USE_PLATFORM_ANDROID_KHR=1
)

target_link_libraries(hellovkjni PUBLIC
    vulkan
    $<LINK_LIBRARY:WHOLE_ARCHIVE,game-activity::game-activity_static>
    game-activity::game-activity
    android
    log
    glm::glm
)
