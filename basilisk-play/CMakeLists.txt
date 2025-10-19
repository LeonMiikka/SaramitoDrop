

cmake_minimum_required(VERSION 3.16)
project(basilisk_play C)

# Helper: creates build + run targets for a Basilisk simulation .c file
# Usage: add_basilisk_sim(NAME bump SRC bump.c)
function(add_basilisk_sim)
    set(options)
    set(oneValueArgs NAME SRC)
    cmake_parse_arguments(ARG "${options}" "${oneValueArgs}" "" ${ARGN})
    if(NOT ARG_NAME OR NOT ARG_SRC)
        message(FATAL_ERROR "add_basilisk_sim requires NAME and SRC")
    endif()

    # Binary path (in build dir)
    set(BIN "${CMAKE_CURRENT_BINARY_DIR}/${ARG_NAME}")

    # Build the sim using qcc; run qcc in the SOURCE dir (it writes intermediates there)
    add_custom_command(
            OUTPUT ${BIN}
            COMMAND /usr/bin/env
            CC=/usr/bin/gcc
            PATH=/usr/bin:/bin:/usr/local/bin:$ENV{PATH}
            qcc -g -O2 -Wall ${ARG_SRC} -o ${BIN} -L$BASILISK/gl -lglutils -lfb_tiny -lm
            DEPENDS ${CMAKE_SOURCE_DIR}/${ARG_SRC}
            WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
            COMMENT "Building ${ARG_NAME} with qcc"
            VERBATIM
    )

    # A build target (appears as 'build_<name>' in CLion)
    add_custom_target(build_${ARG_NAME} ALL DEPENDS ${BIN})

    # A runnable target CLion recognizes as an executable
    add_executable(run_${ARG_NAME} IMPORTED)
    set_target_properties(run_${ARG_NAME} PROPERTIES
            IMPORTED_LOCATION ${BIN}
            BUILD_BY_DEFAULT TRUE
    )
    add_dependencies(run_${ARG_NAME} build_${ARG_NAME})
endfunction()

# ---- Declare your sims here ----
add_basilisk_sim(NAME saramito    SRC saramito.c)
add_basilisk_sim(NAME sd    SRC sd.c)
add_basilisk_sim(NAME sd_main SRC sd_main.c)
# add_basilisk_sim(NAME droplet SRC droplet.c)   # <- enable after you add droplet.c
# add_basilisk_sim(NAME wave    SRC wave.c)      # <- add more as you go