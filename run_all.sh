#!/bin/bash
# Boot.dev C Practice - Test Runner Script
# Executes all lesson tests and displays progress summary

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Build directory
BUILD_DIR="build"

# Check if build directory exists
if [ ! -d "$BUILD_DIR" ]; then
    echo -e "${YELLOW}Build directory not found. Running cmake...${NC}"
    mkdir -p "$BUILD_DIR"
    cd "$BUILD_DIR"
    cmake ..
    cd ..
fi

# Build all targets
echo -e "${BLUE}Building all targets...${NC}"
cd "$BUILD_DIR"
make -j$(nproc) 2>&1 | tail -5
cd ..

echo ""
echo -e "${BLUE}========================================${NC}"
echo -e "${BLUE}   Boot.dev C Practice - Test Results  ${NC}"
echo -e "${BLUE}========================================${NC}"
echo ""

# Counters
total_pass=0
total_fail=0

# Function to run a test and track results
run_test() {
    local test_name=$1
    
    if [ -f "$BUILD_DIR/$test_name" ]; then
        if "$BUILD_DIR/$test_name" > /dev/null 2>&1; then
            echo -e "  ${GREEN}✓${NC} $test_name"
            return 0
        else
            echo -e "  ${RED}✗${NC} $test_name"
            return 1
        fi
    else
        echo -e "  ${YELLOW}?${NC} $test_name (not built)"
        return 1
    fi
}

# Chapter 4: Enums
echo -e "${YELLOW}Chapter 4: Enums${NC}"
ch4_pass=0
ch4_fail=0
for i in 01 02 03 04; do
    if run_test "lesson_04_$i"; then
        ch4_pass=$((ch4_pass + 1))
        total_pass=$((total_pass + 1))
    else
        ch4_fail=$((ch4_fail + 1))
        total_fail=$((total_fail + 1))
    fi
done
echo -e "  Summary: ${GREEN}$ch4_pass passed${NC}, ${RED}$ch4_fail failed${NC}"
echo ""

# Chapter 5: Unions
echo -e "${YELLOW}Chapter 5: Unions${NC}"
ch5_pass=0
ch5_fail=0
for i in 01 02 03 04; do
    if run_test "lesson_05_$i"; then
        ch5_pass=$((ch5_pass + 1))
        total_pass=$((total_pass + 1))
    else
        ch5_fail=$((ch5_fail + 1))
        total_fail=$((total_fail + 1))
    fi
done
echo -e "  Summary: ${GREEN}$ch5_pass passed${NC}, ${RED}$ch5_fail failed${NC}"
echo ""

# Chapter 6: Stack and Heap
echo -e "${YELLOW}Chapter 6: Stack and Heap${NC}"
ch6_pass=0
ch6_fail=0
for i in 01 02 03 04 05 06 07 08; do
    if run_test "lesson_06_$i"; then
        ch6_pass=$((ch6_pass + 1))
        total_pass=$((total_pass + 1))
    else
        ch6_fail=$((ch6_fail + 1))
        total_fail=$((total_fail + 1))
    fi
done
echo -e "  Summary: ${GREEN}$ch6_pass passed${NC}, ${RED}$ch6_fail failed${NC}"
echo ""

# Chapter 7: Advanced Pointers
echo -e "${YELLOW}Chapter 7: Advanced Pointers${NC}"
ch7_pass=0
ch7_fail=0
for i in 01 02 03 04 05 06; do
    if run_test "lesson_07_$i"; then
        ch7_pass=$((ch7_pass + 1))
        total_pass=$((total_pass + 1))
    else
        ch7_fail=$((ch7_fail + 1))
        total_fail=$((total_fail + 1))
    fi
done
echo -e "  Summary: ${GREEN}$ch7_pass passed${NC}, ${RED}$ch7_fail failed${NC}"
echo ""

# Chapter 8: Data Structures
echo -e "${YELLOW}Chapter 8: Data Structures${NC}"
ch8_pass=0
ch8_fail=0
for i in 01 02 03 04 05 06; do
    if run_test "lesson_08_$i"; then
        ch8_pass=$((ch8_pass + 1))
        total_pass=$((total_pass + 1))
    else
        ch8_fail=$((ch8_fail + 1))
        total_fail=$((total_fail + 1))
    fi
done
echo -e "  Summary: ${GREEN}$ch8_pass passed${NC}, ${RED}$ch8_fail failed${NC}"
echo ""

# Chapter 9: Snek Objects
echo -e "${YELLOW}Chapter 9: Snek Objects${NC}"
ch9_pass=0
ch9_fail=0
for i in 01 02 03 04 05 06 07 08; do
    if run_test "lesson_09_$i"; then
        ch9_pass=$((ch9_pass + 1))
        total_pass=$((total_pass + 1))
    else
        ch9_fail=$((ch9_fail + 1))
        total_fail=$((total_fail + 1))
    fi
done
echo -e "  Summary: ${GREEN}$ch9_pass passed${NC}, ${RED}$ch9_fail failed${NC}"
echo ""

# Chapter 10: Reference Counting
echo -e "${YELLOW}Chapter 10: Reference Counting${NC}"
ch10_pass=0
ch10_fail=0
for i in 01 02 03 04 05 06 07; do
    if run_test "lesson_10_$i"; then
        ch10_pass=$((ch10_pass + 1))
        total_pass=$((total_pass + 1))
    else
        ch10_fail=$((ch10_fail + 1))
        total_fail=$((total_fail + 1))
    fi
done
echo -e "  Summary: ${GREEN}$ch10_pass passed${NC}, ${RED}$ch10_fail failed${NC}"
echo ""

# Chapter 11: Mark and Sweep
echo -e "${YELLOW}Chapter 11: Mark and Sweep${NC}"
ch11_pass=0
ch11_fail=0
for i in 01 02 03 04 05 06 07 08 09 10; do
    if run_test "lesson_11_$i"; then
        ch11_pass=$((ch11_pass + 1))
        total_pass=$((total_pass + 1))
    else
        ch11_fail=$((ch11_fail + 1))
        total_fail=$((total_fail + 1))
    fi
done
echo -e "  Summary: ${GREEN}$ch11_pass passed${NC}, ${RED}$ch11_fail failed${NC}"
echo ""

# Property Tests
echo -e "${YELLOW}Property Tests${NC}"
prop_pass=0
prop_fail=0
for test in test_bootlib test_build_system test_stack_pushpop test_refcount_increment test_refcount_decrement test_mark_phase test_sweep_phase; do
    if run_test "$test"; then
        prop_pass=$((prop_pass + 1))
        total_pass=$((total_pass + 1))
    else
        prop_fail=$((prop_fail + 1))
        total_fail=$((total_fail + 1))
    fi
done
echo -e "  Summary: ${GREEN}$prop_pass passed${NC}, ${RED}$prop_fail failed${NC}"
echo ""

# Final Summary
echo -e "${BLUE}========================================${NC}"
echo -e "${BLUE}           FINAL SUMMARY               ${NC}"
echo -e "${BLUE}========================================${NC}"
echo -e "Total Tests: $((total_pass + total_fail))"
echo -e "${GREEN}Passed: $total_pass${NC}"
echo -e "${RED}Failed: $total_fail${NC}"

if [ $total_fail -eq 0 ]; then
    echo ""
    echo -e "${GREEN}🎉 All tests passed! Great work!${NC}"
    exit 0
else
    echo ""
    echo -e "${RED}Some tests failed. Keep practicing!${NC}"
    exit 1
fi
