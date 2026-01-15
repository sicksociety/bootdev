#!/bin/bash
# Boot.dev C Practice - Single Lesson Test Runner
# Run a specific lesson test by chapter and lesson number

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

BUILD_DIR="build"

# Prompt for chapter number
echo -e "${BLUE}========================================${NC}"
echo -e "${BLUE}   Boot.dev C Practice - Run Lesson    ${NC}"
echo -e "${BLUE}========================================${NC}"
echo ""
echo "Available chapters:"
echo "  4  - Enums (lessons 1-4)"
echo "  5  - Unions (lessons 1-4)"
echo "  6  - Stack and Heap (lessons 1-8)"
echo "  7  - Advanced Pointers (lessons 1-6)"
echo "  8  - Data Structures (lessons 1-6)"
echo "  9  - Snek Objects (lessons 1-8)"
echo "  10 - Reference Counting (lessons 1-7)"
echo "  11 - Mark and Sweep (lessons 1-10)"
echo ""

read -p "Enter chapter number (4-11): " chapter
read -p "Enter lesson number: " lesson

# Validate input
if [[ ! "$chapter" =~ ^[0-9]+$ ]] || [[ ! "$lesson" =~ ^[0-9]+$ ]]; then
    echo -e "${RED}Error: Please enter valid numbers${NC}"
    exit 1
fi

# Format chapter and lesson numbers with leading zeros
chapter_formatted=$(printf "%02d" "$chapter")
lesson_formatted=$(printf "%02d" "$lesson")

# Build test name
test_name="lesson_${chapter_formatted}_${lesson_formatted}"

# Check if build directory exists
if [ ! -d "$BUILD_DIR" ]; then
    echo -e "${YELLOW}Build directory not found. Running cmake...${NC}"
    mkdir -p "$BUILD_DIR"
    cd "$BUILD_DIR"
    cmake ..
    cd ..
fi

# Build the specific target
echo ""
echo -e "${BLUE}Building ${test_name}...${NC}"
cd "$BUILD_DIR"
make "$test_name" 2>&1
build_result=$?
cd ..

if [ $build_result -ne 0 ]; then
    echo -e "${RED}Build failed for ${test_name}${NC}"
    exit 1
fi

# Run the test
echo ""
echo -e "${BLUE}Running ${test_name}...${NC}"
echo -e "${BLUE}----------------------------------------${NC}"

if [ -f "$BUILD_DIR/$test_name" ]; then
    "$BUILD_DIR/$test_name"
    test_result=$?
    echo -e "${BLUE}----------------------------------------${NC}"
    if [ $test_result -eq 0 ]; then
        echo -e "${GREEN}✓ Test passed!${NC}"
    else
        echo -e "${RED}✗ Test failed (exit code: $test_result)${NC}"
    fi
else
    echo -e "${RED}Error: Test executable not found: $BUILD_DIR/$test_name${NC}"
    exit 1
fi
