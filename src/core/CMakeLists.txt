message(STATUS "Building core module")

add_library(${PROJECT_NAME}-core SHARED
    freewb.cpp
    candidatelist.cpp
    enginemanager.cpp
    committer.cpp
    chttrans.cpp
    charwidth.cpp
    punc.cpp
    virtualkeyboard.cpp
    special.cpp
    state/idle.cpp
    state/adduserphrase.cpp
    state/deleteuserphrase.cpp
    state/tempenglish.cpp
    state/temppinyin.cpp
    state/statemanager.cpp
)
target_include_directories(${PROJECT_NAME}-core PUBLIC
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src/core
    ${CMAKE_SOURCE_DIR}/src/ipc
    ${CMAKE_SOURCE_DIR}/src/engine)
target_link_libraries(${PROJECT_NAME}-core PUBLIC ${PROJECT_NAME}-utils ${PROJECT_NAME}-ipc ${PROJECT_NAME}-engine-wbzx ${PROJECT_NAME}-engine-py ${PROJECT_NAME}-engine-wbpy ${PROJECT_NAME}-engine-en)

find_package(PkgConfig REQUIRED)
pkg_check_modules(OPENCC REQUIRED opencc)
target_include_directories(${PROJECT_NAME}-core PUBLIC ${OPENCC_INCLUDE_DIRS})
target_link_libraries(${PROJECT_NAME}-core PUBLIC ${OPENCC_LINK_LIBRARIES})

install(TARGETS ${PROJECT_NAME}-core DESTINATION ${FREEWB_INSTALL_LIBDIR})
