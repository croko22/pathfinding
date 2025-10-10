#!/bin/bash

# Exit immediately if a command exits with a non-zero status.
set -e

ACTION=${1:-help}
TARGET=${2}
TARGET_PATH="bin/${TARGET}"

# Function to display usage information.
usage() {
    echo "Usage: $0 [action] [target]"
    echo "Actions:"
    echo "  build         Compile all targets using the Makefile."
    echo "  run <target>  Build and execute a specific target (e.g., visualizer)."
    echo "  clean         Remove all compiled files and binaries."
    echo "  rebuild       Clean and then build all targets."
    exit 1
}

# Function to build all targets.
build_all() {
    echo "Building all targets..."
    make all
}

# Function to run a specific target.
run_target() {
    if [ -z "$TARGET" ]; then
        echo "Error: 'run' action requires a target name."
        usage
    fi

    echo "Building target: ${TARGET}..."
    make "${TARGET_PATH}"

    echo "Executing ${TARGET_PATH}..."
    echo "------------------------------------------"
    ./"${TARGET_PATH}"
}

# Function to clean the project.
clean_project() {
    echo "Cleaning project..."
    make clean
    echo "Project cleaned."
}

# Main logic using a case statement.
case "$ACTION" in
    build)
        build_all
        ;;
    run)
        run_target
        ;;
    clean)
        clean_project
        ;;
    rebuild)
        clean_project
        build_all
        ;;
    help|--help|-h|*)
        usage
        ;;
esac

exit 0
