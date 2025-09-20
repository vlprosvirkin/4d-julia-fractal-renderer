#!/bin/bash

# =============================================================================
# Quick Test Runner for Morphosis Project
# =============================================================================
# Fast, lightweight testing for basic functionality and common issues
# =============================================================================

set -euo pipefail

# Colors
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m'

PROJECT_DIR="/Users/vlprosvirkin/Projects/Cursor hackathon/cursor-reverse-hackathon"

print_status() {
    echo -e "${BLUE}[INFO]${NC} $1"
}

print_success() {
    echo -e "${GREEN}[PASS]${NC} $1"
}

print_error() {
    echo -e "${RED}[FAIL]${NC} $1"
}

print_warning() {
    echo -e "${YELLOW}[WARN]${NC} $1"
}

# =============================================================================
# Quick Tests
# =============================================================================

test_compilation() {
    print_status "Testing compilation..."
    
    cd "$PROJECT_DIR"
    
    # Clean and build
    make clean 2>/dev/null || true
    
    # Try to build and capture output
    local build_output=$(make -j4 2>&1)
    local build_exit_code=$?
    
    if [ $build_exit_code -eq 0 ]; then
        print_success "Compilation successful"
        return 0
    else
        print_error "Compilation failed"
        
        # Analyze common issues
        if echo "$build_output" | grep -q "glewExperimental"; then
            print_warning "GLEW initialization issue detected"
        fi
        
        if echo "$build_output" | grep -q "glGenVertexArrays"; then
            print_warning "OpenGL VAO functions not available (macOS compatibility issue)"
        fi
        
        if echo "$build_output" | grep -q "deprecated"; then
            print_warning "OpenGL deprecated functions detected (macOS 10.14+)"
        fi
        
        # Show first few errors
        echo "$build_output" | head -10 | sed 's/^/  /'
        
        return 1
    fi
}

test_basic_execution() {
    print_status "Testing basic execution..."
    
    # Test with default parameters
    if timeout 10s ./morphosis -d < /dev/null > /dev/null 2>&1; then
        print_success "Basic execution successful"
        return 0
    else
        print_error "Basic execution failed"
        return 1
    fi
}

test_memory_leaks() {
    print_status "Testing for obvious memory issues..."
    
    # Quick memory test with AddressSanitizer if available
    if ldd ./morphosis 2>/dev/null | grep -q "libasan" || otool -L ./morphosis 2>/dev/null | grep -q "libasan"; then
        print_status "AddressSanitizer detected, running memory test..."
        
        if timeout 15s ./morphosis -d < /dev/null > /dev/null 2>&1; then
            print_success "No obvious memory errors detected"
            return 0
        else
            print_warning "Potential memory issues detected (check output above)"
            return 1
        fi
    else
        print_warning "AddressSanitizer not enabled, skipping memory test"
        return 0
    fi
}

test_input_validation() {
    print_status "Testing input validation..."
    
    local failed=0
    
    # Test invalid arguments
    if ./morphosis 2>/dev/null; then
        print_error "Should fail with no arguments"
        ((failed++))
    else
        print_success "Correctly rejects no arguments"
    fi
    
    # Test invalid step size
    if ./morphosis 999 0 0 0 0 2>/dev/null; then
        print_error "Should fail with invalid step size"
        ((failed++))
    else
        print_success "Correctly rejects invalid step size"
    fi
    
    # Test negative step size
    if ./morphosis -0.1 0 0 0 0 2>/dev/null; then
        print_error "Should fail with negative step size"
        ((failed++))
    else
        print_success "Correctly rejects negative step size"
    fi
    
    return $failed
}

test_file_operations() {
    print_status "Testing file operations..."
    
    # Test with non-existent file
    if ./morphosis -m nonexistent.mat 2>/dev/null; then
        print_error "Should fail with non-existent file"
        return 1
    else
        print_success "Correctly handles non-existent files"
    fi
    
    return 0
}

test_resource_limits() {
    print_status "Testing resource limits..."
    
    # Set memory limit (macOS uses different ulimit options)
    if ulimit -v 1048576 2>/dev/null; then
        print_info "Set memory limit to 1GB"
    else
        print_warning "Could not set memory limit (macOS limitation)"
    fi
    
    # Test with reasonable parameters
    if timeout 20s ./morphosis 0.1 0.1 0.1 0.1 0.1 < /dev/null > /dev/null 2>&1; then
        print_success "Runs within memory limits"
        return 0
    else
        print_warning "May exceed memory limits with large computations"
        return 1
    fi
}

# =============================================================================
# Main
# =============================================================================

main() {
    echo "=============================================================================="
    echo "Quick Test Runner for Morphosis Project"
    echo "=============================================================================="
    
    local total_tests=0
    local passed_tests=0
    
    # Run tests
    tests=(
        "test_compilation:Compilation"
        "test_basic_execution:Basic Execution"
        "test_memory_leaks:Memory Leaks"
        "test_input_validation:Input Validation"
        "test_file_operations:File Operations"
        "test_resource_limits:Resource Limits"
    )
    
    for test in "${tests[@]}"; do
        local test_func="${test%%:*}"
        local test_name="${test#*:}"
        
        echo ""
        echo "Running: $test_name"
        echo "----------------------------------------"
        
        ((total_tests++))
        if $test_func; then
            ((passed_tests++))
        fi
    done
    
    echo ""
    echo "=============================================================================="
    echo "Quick Test Results"
    echo "=============================================================================="
    echo "Total tests: $total_tests"
    echo "Passed: $passed_tests"
    echo "Failed: $((total_tests - passed_tests))"
    
    if [ $passed_tests -eq $total_tests ]; then
        print_success "All quick tests passed!"
        echo ""
        echo "For comprehensive testing, run: ./safe_test_run.sh"
        return 0
    else
        print_error "Some tests failed. Review output above."
        echo ""
        echo "For detailed analysis, run: ./safe_test_run.sh"
        return 1
    fi
}

# Run main function
main "$@"
