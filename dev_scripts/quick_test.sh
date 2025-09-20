#!/bin/bash
# Quick test script for morphosis project

echo "Building and testing morphosis..."
cd cursor-reverse-hackathon
make clean
make

if [ $? -eq 0 ]; then
    echo "Build successful! Running with default parameters..."
    ./morphosis -d
else
    echo "Build failed!"
    exit 1
fi
