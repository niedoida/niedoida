if (WIN32)
    file (GLOB DLLS lib/*.dll)
    install (FILES ${DLLS} DESTINATION bin)
endif ()