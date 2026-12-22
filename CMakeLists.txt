set(bok_sources
    src/back/asic.cpp
    src/back/asic.h
    src/bok/builder.cpp
    src/bok/builder.h
    src/bok/unpacker.cpp
    src/bok/unpacker.h
    src/build.cpp
    src/build.h
    src/compare.cpp
    src/compare.h
    src/format/astg.cpp
    src/format/astg.h
    src/format/bok.cpp
    src/format/bok.h
    src/format/cell.cpp
    src/format/cell.h
    src/format/cog.cpp
    src/format/cog.h
    src/format/dot.cpp
    src/format/dot.h
    src/format/flow.cpp
    src/format/flow.h
    src/format/gc.cpp
    src/format/gc.h
    src/format/gds.cpp
    src/format/gds.h
    src/format/mod.cpp
    src/format/mod.h
    src/format/param.cpp
    src/format/param.h
    src/format/prs.cpp
    src/format/prs.h
    src/format/spice.cpp
    src/format/spice.h
    src/format/vcd.cpp
    src/format/vcd.h
    src/format/verilog.cpp
    src/format/verilog.h
    src/format.cpp
    src/format.h
    src/mod.cpp
    src/mod.h
    src/pass/chp_to_flow.cpp
    src/pass/chp_to_flow.h
    src/pass/flow_to_verilog.cpp
    src/pass/flow_to_verilog.h
    src/pass/hse_to_prs.cpp
    src/pass/hse_to_prs.h
    src/pass/link.cpp
    src/pass/link.h
    src/pass/prs_to_spi.cpp
    src/pass/prs_to_spi.h
    src/pass/spi_to_gds.cpp
    src/pass/spi_to_gds.h
    src/show.cpp
    src/show.h
    src/sim.cpp
    src/sim.h
    src/tech.cpp
    src/tech.h
    src/unpack.cpp
    src/unpack.h
)

# The Make build writes src/version.h; keep CMake's version in the build tree.
file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/generated")
configure_file(src/main.cpp "${CMAKE_CURRENT_BINARY_DIR}/generated/main.cpp" COPYONLY)
file(GENERATE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/generated/version.h"
    CONTENT "const char *version = \"v${BOK_VERSION}\";\n")
add_library(bok_cli_core OBJECT ${bok_sources})
target_include_directories(bok_cli_core PUBLIC . src "${GRAPHVIZ_INCLUDE_DIR}")
target_compile_definitions(bok_cli_core PUBLIC GRAPHVIZ_SUPPORTED=1)
target_link_libraries(bok_cli_core PUBLIC
    bok_interpret_sch bok_interpret_prs bok_interpret_hse bok_interpret_chp
    bok_interpret_bok bok_bok bok_chp bok_interpret_gc bok_gc bok_interpret_flow
    bok_interpret_verilog bok_interpret_arithmetic bok_interpret_boolean bok_hse
    bok_prs bok_sch bok_interpret_phy bok_flow bok_verilog bok_phy bok_petri
    bok_arithmetic bok_boolean bok_parse_verilog bok_parse_prs bok_parse_cog
    bok_parse_gc bok_parse_chp bok_parse_astg bok_parse_spice bok_parse_dot
    bok_parse_expression bok_parse_bok bok_parse bok_common
    ${GRAPHVIZ_GVC_LIBRARY} ${GRAPHVIZ_CGRAPH_LIBRARY} ${CMAKE_DL_LIBS})

add_executable(bok "${CMAKE_CURRENT_BINARY_DIR}/generated/main.cpp")
target_link_libraries(bok PRIVATE bok_cli_core)

install(TARGETS bok RUNTIME DESTINATION bin)

if(BUILD_TESTING)
    file(GLOB fixtures CONFIGURE_DEPENDS "tests/cog/*.cog")
    foreach(fixture IN LISTS fixtures)
        get_filename_component(fixture_name "${fixture}" NAME)
        configure_file("${fixture}" "${CMAKE_CURRENT_BINARY_DIR}/tests/cog/${fixture_name}" COPYONLY)
    endforeach()
    set(bok_test_sources
        tests/synthesize.cpp
    )
    if(bok_test_sources)
        add_executable(bok_cli_test ${bok_test_sources})
        target_link_libraries(bok_cli_test PRIVATE bok_cli_core GTest::gtest_main)
        add_test(NAME cli COMMAND bok_cli_test)
    endif()
endif()
