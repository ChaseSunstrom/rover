file(GLOB SRCS "src/*.c")
file(GLOB INCLUDE_DIRS "../../../include")
idf_component_register(SRCS ${SRCS} INCLUDE_DIRS ${INCLUDE_DIRS})
