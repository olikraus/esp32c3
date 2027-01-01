file(GLOB SRCS "hello_oled.c" "u8g2/*.c")
idf_component_register(SRCS ${SRCS}
                    INCLUDE_DIRS "." "u8g2")
