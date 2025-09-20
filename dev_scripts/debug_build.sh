#!/bin/bash
# Debug build script for morphosis project

echo "Building debug version..."
clang -g -O0 -fsanitize=address -Wall -Wextra -Werror \
    -I./includes -I./libft \
    -o morphosis_debug \
    srcs/*.c \
    ./libft/libft.a \
    -framework OpenGL -lGLEW -lglfw \
    -lssl -lcrypto -L/usr/local/opt/openssl@3/lib -I/usr/local/opt/openssl@3/include

echo "Debug build complete: morphosis_debug"
