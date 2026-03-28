find_package(Doxygen QUIET)

if (DOXYGEN_FOUND)
    set(LIBATN_DOXYFILE_IN "${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile")
    set(LIBATN_DOXYFILE_OUT "${CMAKE_CURRENT_BINARY_DIR}/Doxyfile")

    configure_file("${LIBATN_DOXYFILE_IN}" "${LIBATN_DOXYFILE_OUT}" COPYONLY)

    add_custom_target(docs
        COMMAND "${DOXYGEN_EXECUTABLE}" "${LIBATN_DOXYFILE_OUT}"
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
        COMMENT "Generating API documentation with Doxygen"
        VERBATIM
    )

    install(
        DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/html/"
        DESTINATION "${CMAKE_INSTALL_DOCDIR}"
        OPTIONAL
    )
else()
    message(STATUS "Doxygen not found: docs target will be unavailable")
endif ()
