#!/bin/bash

# =============================================================================
# Safe Test Runner for Morphosis Project
# =============================================================================
# This script provides a secure, isolated environment for testing the 
# Morphosis 4D Julia set fractal visualization project
# =============================================================================

set -euo pipefail  # Exit on error, undefined vars, pipe failures

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Configuration
PROJECT_DIR="/Users/vlprosvirkin/Projects/Cursor hackathon/cursor-reverse-hackathon"
TEST_USER="morphosis_test"
TEST_DIR="/tmp/morphosis_test_$$"
MAX_MEMORY_MB=2048
MAX_CPU_SECONDS=300
MAX_OUTPUT_SIZE_MB=100

# Test cases
declare -a TEST_CASES=(
    "default:./morphosis -d"
    "small_step:./morphosis 0.1 0.2 0.3 0.4 0.5"
    "medium_step:./morphosis 0.05 0.1 0.2 0.3 0.4"
    "large_step:./morphosis 0.5 0.1 0.2 0.3 0.4"
)

# =============================================================================
# Utility Functions
# =============================================================================

print_header() {
    echo -e "${BLUE}=============================================================================${NC}"
    echo -e "${BLUE}$1${NC}"
    echo -e "${BLUE}=============================================================================${NC}"
}

print_success() {
    echo -e "${GREEN}✓ $1${NC}"
}

print_warning() {
    echo -e "${YELLOW}⚠ $1${NC}"
}

print_error() {
    echo -e "${RED}✗ $1${NC}"
}

print_info() {
    echo -e "${BLUE}ℹ $1${NC}"
}

# =============================================================================
# Environment Setup
# =============================================================================

setup_environment() {
    print_header "Setting up isolated test environment"
    
    # Create test directory
    mkdir -p "$TEST_DIR"
    print_success "Created test directory: $TEST_DIR"
    
    # Set resource limits
    ulimit -v $((MAX_MEMORY_MB * 1024))  # Memory limit in KB
    ulimit -t $MAX_CPU_SECONDS           # CPU time limit in seconds
    ulimit -f $((MAX_OUTPUT_SIZE_MB * 1024))  # File size limit in KB
    
    print_success "Set resource limits:"
    print_info "  Memory: ${MAX_MEMORY_MB}MB"
    print_info "  CPU time: ${MAX_CPU_SECONDS}s"
    print_info "  Output size: ${MAX_OUTPUT_SIZE_MB}MB"
    
    # Change to project directory
    cd "$PROJECT_DIR"
    print_success "Changed to project directory: $PROJECT_DIR"
}

# =============================================================================
# Build System
# =============================================================================

build_project() {
    print_header "Building project with security flags"
    
    # Clean previous builds
    if [ -f "Makefile" ]; then
        make clean 2>/dev/null || true
        print_success "Cleaned previous build"
    fi
    
    # Build with security flags
    print_info "Building with AddressSanitizer and security flags..."
    
    # Backup original Makefile
    cp Makefile Makefile.backup 2>/dev/null || true
    
    # Modify Makefile to add security flags
    sed -i.bak 's/FLAGS = -O3 -Wall -I$(INC_DIR) -I$(LIB_INC_DIR)/FLAGS = -g -O0 -Wall -Wextra -Werror -I$(INC_DIR) -I$(LIB_INC_DIR) -fsanitize=address -fsanitize=undefined -fstack-protector-strong -D_FORTIFY_SOURCE=2/' Makefile
    
    # Build the project
    if make -j$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4); then
        print_success "Project built successfully with security flags"
    else
        print_error "Build failed with security flags, trying standard build..."
        # Restore original Makefile
        mv Makefile.backup Makefile 2>/dev/null || true
        if make; then
            print_warning "Project built with standard flags (security features disabled)"
        else
            print_error "Build failed completely"
            return 1
        fi
    fi
    
    # Verify executable exists
    if [ -f "./morphosis" ]; then
        print_success "Executable created: ./morphosis"
        ls -la ./morphosis
    else
        print_error "Executable not found after build"
        return 1
    fi
}

# =============================================================================
# Static Analysis
# =============================================================================

run_static_analysis() {
    print_header "Running static code analysis"
    
    # Check if cppcheck is available
    if command -v cppcheck >/dev/null 2>&1; then
        print_info "Running cppcheck analysis..."
        cppcheck --enable=all --inconclusive --std=c99 --suppress=missingIncludeSystem \
                 --suppress=unusedFunction --suppress=unusedVariable \
                 srcs/ includes/ 2>&1 | tee "$TEST_DIR/cppcheck_report.txt" || true
        print_success "cppcheck analysis completed"
    else
        print_warning "cppcheck not available, skipping static analysis"
    fi
    
    # Check for common security issues with grep
    print_info "Checking for common security issues..."
    
    # Check for unsafe functions
    local unsafe_functions=("strcpy" "strcat" "sprintf" "gets" "scanf")
    for func in "${unsafe_functions[@]}"; do
        if grep -r "$func" srcs/ includes/ >/dev/null 2>&1; then
            print_warning "Found potentially unsafe function: $func"
            grep -rn "$func" srcs/ includes/ | head -5
        fi
    done
    
    # Check for buffer overflow patterns
    if grep -r "sprintf.*%d" srcs/ >/dev/null 2>&1; then
        print_warning "Found sprintf with %d format - potential buffer overflow"
        grep -rn "sprintf.*%d" srcs/
    fi
    
    print_success "Static analysis completed"
}

# =============================================================================
# Test Execution
# =============================================================================

run_test_case() {
    local test_name="$1"
    local test_command="$2"
    local test_output="$TEST_DIR/test_${test_name}.log"
    local test_error="$TEST_DIR/test_${test_name}_error.log"
    
    print_info "Running test: $test_name"
    print_info "Command: $test_command"
    
    # Run test with timeout and capture output
    if timeout 30s bash -c "$test_command" > "$test_output" 2> "$test_error"; then
        print_success "Test '$test_name' completed successfully"
        
        # Check output size
        local output_size=$(stat -f%z "$test_output" 2>/dev/null || stat -c%s "$test_output" 2>/dev/null || echo 0)
        if [ "$output_size" -gt $((MAX_OUTPUT_SIZE_MB * 1024 * 1024)) ]; then
            print_warning "Test output is very large: ${output_size} bytes"
        fi
        
        # Show last few lines of output
        if [ -s "$test_output" ]; then
            print_info "Last 5 lines of output:"
            tail -5 "$test_output" | sed 's/^/  /'
        fi
        
        return 0
    else
        local exit_code=$?
        print_error "Test '$test_name' failed with exit code: $exit_code"
        
        # Show error output
        if [ -s "$test_error" ]; then
            print_info "Error output:"
            cat "$test_error" | sed 's/^/  /'
        fi
        
        # Show last few lines of output
        if [ -s "$test_output" ]; then
            print_info "Last 5 lines of output:"
            tail -5 "$test_output" | sed 's/^/  /'
        fi
        
        return 1
    fi
}

run_all_tests() {
    print_header "Running test cases"
    
    local passed=0
    local failed=0
    
    for test_case in "${TEST_CASES[@]}"; do
        local test_name="${test_case%%:*}"
        local test_command="${test_case#*:}"
        
        if run_test_case "$test_name" "$test_command"; then
            ((passed++))
        else
            ((failed++))
        fi
        
        echo ""  # Empty line for readability
    done
    
    print_header "Test Results Summary"
    print_success "Passed: $passed"
    if [ $failed -gt 0 ]; then
        print_error "Failed: $failed"
    else
        print_success "Failed: $failed"
    fi
    
    return $failed
}

# =============================================================================
# Memory Analysis
# =============================================================================

run_memory_analysis() {
    print_header "Running memory analysis with Valgrind"
    
    if command -v valgrind >/dev/null 2>&1; then
        print_info "Running Valgrind memory check on default test..."
        
        # Run a simple test with valgrind
        valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes \
                 --error-exitcode=1 --log-file="$TEST_DIR/valgrind_report.txt" \
                 ./morphosis -d < /dev/null > "$TEST_DIR/valgrind_output.log" 2>&1 || true
        
        if [ -f "$TEST_DIR/valgrind_report.txt" ]; then
            print_success "Valgrind analysis completed"
            
            # Check for memory leaks
            if grep -q "definitely lost" "$TEST_DIR/valgrind_report.txt"; then
                print_warning "Memory leaks detected:"
                grep "definitely lost" "$TEST_DIR/valgrind_report.txt" | head -3
            else
                print_success "No memory leaks detected"
            fi
            
            # Check for errors
            if grep -q "ERROR SUMMARY: 0 errors" "$TEST_DIR/valgrind_report.txt"; then
                print_success "No memory errors detected"
            else
                print_warning "Memory errors detected:"
                grep "ERROR SUMMARY" "$TEST_DIR/valgrind_report.txt"
            fi
        fi
    else
        print_warning "Valgrind not available, skipping memory analysis"
    fi
}

# =============================================================================
# Report Generation
# =============================================================================

generate_report() {
    print_header "Generating test report"
    
    local report_file="$TEST_DIR/security_test_report.txt"
    
    {
        echo "Morphosis Security Test Report"
        echo "Generated: $(date)"
        echo "Test Directory: $TEST_DIR"
        echo "Project Directory: $PROJECT_DIR"
        echo ""
        echo "=== BUILD INFORMATION ==="
        if [ -f "./morphosis" ]; then
            echo "Executable size: $(stat -f%z ./morphosis 2>/dev/null || stat -c%s ./morphosis 2>/dev/null) bytes"
            echo "Executable permissions: $(ls -la ./morphosis)"
        fi
        echo ""
        echo "=== RESOURCE LIMITS ==="
        echo "Memory limit: ${MAX_MEMORY_MB}MB"
        echo "CPU time limit: ${MAX_CPU_SECONDS}s"
        echo "Output size limit: ${MAX_OUTPUT_SIZE_MB}MB"
        echo ""
        echo "=== TEST RESULTS ==="
        echo "Test cases run: ${#TEST_CASES[@]}"
        echo ""
        echo "=== FILES GENERATED ==="
        ls -la "$TEST_DIR"
        echo ""
        echo "=== RECOMMENDATIONS ==="
        echo "1. Review any warnings or errors above"
        echo "2. Check valgrind report for memory issues"
        echo "3. Verify all test cases pass before production use"
        echo "4. Consider running additional security tests"
        
    } > "$report_file"
    
    print_success "Report generated: $report_file"
    
    # Show summary
    print_info "Test summary:"
    cat "$report_file" | grep -E "(Test cases|Memory limit|CPU time|Output size)"
}

# =============================================================================
# Cleanup
# =============================================================================

cleanup() {
    print_header "Cleaning up test environment"
    
    # Kill any remaining processes
    pkill -f morphosis 2>/dev/null || true
    
    # Restore original Makefile if backup exists
    if [ -f "Makefile.backup" ]; then
        mv Makefile.backup Makefile
        print_success "Restored original Makefile"
    fi
    
    # Show test results location
    print_info "Test results saved in: $TEST_DIR"
    print_info "To view results: ls -la $TEST_DIR"
    print_info "To clean up later: rm -rf $TEST_DIR"
    
    print_success "Cleanup completed"
}

# =============================================================================
# Main Execution
# =============================================================================

main() {
    print_header "Morphosis Security Test Runner"
    print_info "Starting comprehensive security testing..."
    
    # Trap to ensure cleanup on exit
    trap cleanup EXIT
    
    # Run all test phases
    setup_environment
    build_project
    run_static_analysis
    run_all_tests
    run_memory_analysis
    generate_report
    
    print_header "Security testing completed successfully!"
    print_info "Check the report in: $TEST_DIR/security_test_report.txt"
}

# =============================================================================
# Script Entry Point
# =============================================================================

# Check if running from correct directory
if [ ! -f "Makefile" ] && [ ! -f "$PROJECT_DIR/Makefile" ]; then
    print_error "Makefile not found. Please run from project directory or check PROJECT_DIR variable."
    exit 1
fi

# Run main function
main "$@"
