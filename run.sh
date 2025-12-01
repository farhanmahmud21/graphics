#!/bin/bash

echo "========================================"
echo "  Building OpenGL Project (macOS)"
echo "========================================"
echo ""

# Compile for macOS
# -framework GLUT: Links the GLUT framework
# -framework OpenGL: Links the OpenGL framework
# -Wno-deprecated: Suppresses deprecation warnings (GLUT is deprecated on macOS)

gcc project.c -o project -framework GLUT -framework OpenGL -Wno-deprecated

if [ $? -eq 0 ]; then
    echo "Build successful!"
    echo ""
    echo "Running project..."
    echo "========================================"
    ./project
else
    echo ""
    echo "Build failed! Check for errors above."
    echo ""
    echo "If you don't have gcc, install Xcode Command Line Tools:"
    echo "  xcode-select --install"
    echo ""
    echo "If GLUT is missing, install freeglut via Homebrew:"
    echo "  brew install freeglut"
fi
