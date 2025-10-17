#!/bin/bash

# Encoder Test Switcher Script
# This script helps you switch between the main WifiConsole program and the encoder test

case "$1" in
    "test")
        echo "Switching to ENCODER TEST mode..."

        if [ ! -d "main" ]; then
            mv src main
            echo "  - Backed up src to main folder"
        fi
        if [ -f "test/test_encoder.cpp" ]; then
            mkdir src
            cp -r test/* src/
            echo "  - Moved test to src folder"
        fi
        echo "Ready for encoder testing! Run: pio run --target upload"
        ;;

    "main")
        echo "Switching to MAIN WifiConsole mode..."
        if [ -d "main" ]; then
            rm -rf src
            mv main src
            echo "  - Restored src from main folder"
        fi
        echo "Ready for WifiConsole! Run: pio run --target upload"
        ;;

    *)
        echo "Usage: $0 {test|main}"
        echo ""
        echo "Commands:"
        echo "  test - Switch to encoder test program"
        echo "  main - Switch back to WifiConsole program"
        echo ""
        echo "Current status of src/:"
        if ls src/*.cpp 1> /dev/null 2>&1; then
            if grep -q "ENCODER TEST" src/*.cpp 2>/dev/null; then
                echo "  - Encoder test program is active"
            elif grep -q "WifiConsole" src/*.cpp 2>/dev/null; then
                echo "  - WifiConsole program is active"
            else
                echo "  - Unknown program in src/"
            fi
        else
            echo "  - No .cpp files found"
        fi
        echo ""
        echo "Files in src/:"
        ls -la src/*.cpp 2>/dev/null || echo "  - No .cpp files found"
        echo ""
        echo "Backup files:"
        ls -la *main/* 2>/dev/null || echo "  - No backup files found"
        ;;
esac