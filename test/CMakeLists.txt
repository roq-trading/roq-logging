set(TARGET_NAME ${PROJECT_NAME}-test)

set(SOURCES logging.cpp pcre2.cpp main.cpp)

add_executable(${TARGET_NAME} ${SOURCES})

target_link_libraries(${TARGET_NAME} PRIVATE ${PROJECT_NAME} ${PROJECT_NAME}-flags ${PROJECT_NAME}-third_party-pcre2 roq-flags::roq-flags pcre2::pcre2-8-static
                                             Catch2::Catch2)

target_compile_definitions(${TARGET_NAME} PRIVATE PCRE2_STATIC PCRE2_CODE_UNIT_WIDTH=8)

if(ROQ_BUILD_TYPE STREQUAL "Release")
  set_target_properties(${TARGET_NAME} PROPERTIES LINK_FLAGS_RELEASE -s)
endif()

add_test(NAME ${TARGET_NAME} COMMAND ${TARGET_NAME})
