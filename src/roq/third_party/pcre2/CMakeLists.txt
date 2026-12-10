set(TARGET_NAME ${PROJECT_NAME}-third_party-pcre2)

set(SOURCES code.cpp match_data.cpp)

add_library(${TARGET_NAME} OBJECT ${SOURCES})

target_link_libraries(${TARGET_NAME} PRIVATE pcre2::pcre2-8-static)

target_compile_definitions(${TARGET_NAME} PRIVATE PCRE2_STATIC PCRE2_CODE_UNIT_WIDTH=8)
