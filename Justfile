
run $BUILD="1": build
    #!/usr/bin/env bash
    set -x 
    if [ ! -d build ] || [ "${BUILD}" == 1 ]; then 
        just build
    fi
    G_MESSAGES_DEBUG=all ./build/src/nepenthes

build:
    meson setup build
    ninja -C build

valgrind: build
    valgrind ./build/src/nepenthes
