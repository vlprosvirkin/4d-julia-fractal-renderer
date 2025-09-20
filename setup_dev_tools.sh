#!/bin/bash

# =============================================================================
# OpenGL Fractal Visualization Project - Development Tools Setup Script
# =============================================================================
# This script installs all necessary tools for debugging and developing
# the 4D Julia set fractal visualization project on macOS
# =============================================================================

set -e  # Exit on any error

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
PURPLE='\033[0;35m'
CYAN='\033[0;36m'
NC='\033[0m' # No Color

# Function to print colored output
print_status() {
    echo -e "${BLUE}[INFO]${NC} $1"
}

print_success() {
    echo -e "${GREEN}[SUCCESS]${NC} $1"
}

print_warning() {
    echo -e "${YELLOW}[WARNING]${NC} $1"
}

print_error() {
    echo -e "${RED}[ERROR]${NC} $1"
}

print_header() {
    echo -e "${PURPLE}=============================================================================${NC}"
    echo -e "${PURPLE}$1${NC}"
    echo -e "${PURPLE}=============================================================================${NC}"
}

# Function to check if command exists
command_exists() {
    command -v "$1" >/dev/null 2>&1
}

# Function to check if Homebrew is installed
check_homebrew() {
    if ! command_exists brew; then
        print_warning "Homebrew not found. Installing Homebrew..."
        /bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
        
        # Add Homebrew to PATH for Apple Silicon Macs
        if [[ $(uname -m) == "arm64" ]]; then
            echo 'eval "$(/opt/homebrew/bin/brew shellenv)"' >> ~/.zshrc
            eval "$(/opt/homebrew/bin/brew shellenv)"
        fi
        
        print_success "Homebrew installed successfully"
    else
        print_success "Homebrew is already installed"
    fi
}

# Function to install core development tools
install_core_tools() {
    print_header "Installing Core Development Tools"
    
    local tools=(
        "cmake"           # Build system
        "git"             # Version control
        "clang-format"    # Code formatting
        "llvm"            # Static analysis (includes clang-tidy)
        "cppcheck"        # Static code analysis
        "valgrind"        # Memory debugging
        "gdb"             # Debugger
        "gprof"           # Profiling
        "pkg-config"      # Library configuration
    )
    
    for tool in "${tools[@]}"; do
        if command_exists "$tool"; then
            print_success "$tool is already installed"
        else
            print_status "Installing $tool..."
            brew install "$tool"
            print_success "$tool installed successfully"
        fi
    done
}

# Function to install OpenGL and graphics libraries
install_graphics_libraries() {
    print_header "Installing OpenGL and Graphics Libraries"
    
    local libs=(
        "glfw"            # Window management
        "glew"            # OpenGL extension loading
        "cglm"            # C OpenGL Math library
        "openssl"         # Cryptographic functions
    )
    
    for lib in "${libs[@]}"; do
        if brew list "$lib" >/dev/null 2>&1; then
            print_success "$lib is already installed"
        else
            print_status "Installing $lib..."
            brew install "$lib"
            print_success "$lib installed successfully"
        fi
    done
}

# Function to install additional development tools
install_additional_tools() {
    print_header "Installing Additional Development Tools"
    
    local tools=(
        "tree"            # Directory structure visualization
        "htop"            # System monitoring
        "ncdu"            # Disk usage analyzer
        "jq"              # JSON processor
        "hexdump"         # Binary file analysis
        "file"            # File type identification
        "strings"         # String extraction
    )
    
    for tool in "${tools[@]}"; do
        if command_exists "$tool"; then
            print_success "$tool is already installed"
        else
            print_status "Installing $tool..."
            brew install "$tool"
            print_success "$tool installed successfully"
        fi
    done
}

# Function to install Python tools for analysis
install_python_tools() {
    print_header "Installing Python Analysis Tools"
    
    if ! command_exists python3; then
        print_status "Installing Python 3..."
        brew install python3
        print_success "Python 3 installed successfully"
    else
        print_success "Python 3 is already installed"
    fi
    
    # Install Python packages for mathematical analysis
    local packages=(
        "numpy"           # Numerical computing
        "matplotlib"      # Plotting
        "scipy"           # Scientific computing
        "pandas"          # Data analysis
    )
    
    for package in "${packages[@]}"; do
        print_status "Installing Python package: $package"
        pip3 install "$package"
        print_success "$package installed successfully"
    done
}

# Function to install 3D model viewing tools
install_3d_tools() {
    print_header "Installing 3D Model Viewing Tools"
    
    local tools=(
        "blender"         # 3D modeling and viewing
        "meshlab"         # 3D mesh processing
    )
    
    for tool in "${tools[@]}"; do
        if command_exists "$tool"; then
            print_success "$tool is already installed"
        else
            print_status "Installing $tool..."
            brew install --cask "$tool"
            print_success "$tool installed successfully"
        fi
    done
}

# Function to create useful aliases
create_aliases() {
    print_header "Creating Useful Aliases"
    
    local alias_file="$HOME/.zshrc"
    
    # Check if aliases already exist
    if grep -q "# OpenGL Fractal Project Aliases" "$alias_file" 2>/dev/null; then
        print_warning "Aliases already exist in $alias_file"
        return
    fi
    
    cat >> "$alias_file" << 'EOF'

# OpenGL Fractal Project Aliases
alias morphosis-debug="clang -g -O0 -fsanitize=address -Wall -Wextra -Werror -I./includes -I./libft -o morphosis_debug"
alias morphosis-profile="clang -pg -O2 -Wall -Wextra -I./includes -I./libft -o morphosis_prof"
alias morphosis-valgrind="valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes"
alias morphosis-gdb="gdb --args"
alias morphosis-build="make clean && make"
alias morphosis-test="make clean && make && ./morphosis -d"
alias morphosis-export="make clean && make && ./morphosis -d && echo 'Press S to save and export'"
alias morphosis-analyze="objdump -d morphosis | head -50"
alias morphosis-deps="otool -L morphosis"
alias morphosis-size="ls -lh morphosis"
alias morphosis-run="make clean && make && ./morphosis"

# Quick debugging commands
alias debug-memory="valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./morphosis"
alias debug-address="clang -fsanitize=address -g -O0 -o morphosis_debug srcs/*.c && ./morphosis_debug"
alias debug-gdb="gdb ./morphosis"
alias profile-gprof="gprof morphosis_prof gmon.out"

EOF
    
    print_success "Aliases added to $alias_file"
    print_warning "Run 'source ~/.zshrc' or restart your terminal to use the new aliases"
}

# Function to create development scripts
create_dev_scripts() {
    print_header "Creating Development Scripts"
    
    local script_dir="$(pwd)/dev_scripts"
    mkdir -p "$script_dir"
    
    # Create debug build script
    cat > "$script_dir/debug_build.sh" << 'EOF'
#!/bin/bash
# Debug build script for morphosis project

echo "Building debug version..."
clang -g -O0 -fsanitize=address -Wall -Wextra -Werror \
    -I./includes -I./libft \
    -o morphosis_debug \
    srcs/*.c \
    ./libft/libft.a \
    -framework OpenGL -lGLEW -lglfw \
    -lssl -lcrypto -L/usr/local/opt/openssl@1.1/lib -I/usr/local/opt/openssl@1.1/include

echo "Debug build complete: morphosis_debug"
EOF
    
    # Create profile build script
    cat > "$script_dir/profile_build.sh" << 'EOF'
#!/bin/bash
# Profile build script for morphosis project

echo "Building profile version..."
clang -pg -O2 -Wall -Wextra \
    -I./includes -I./libft \
    -o morphosis_prof \
    srcs/*.c \
    ./libft/libft.a \
    -framework OpenGL -lGLEW -lglfw \
    -lssl -lcrypto -L/usr/local/opt/openssl@1.1/lib -I/usr/local/opt/openssl@1.1/include

echo "Profile build complete: morphosis_prof"
EOF
    
    # Create memory check script
    cat > "$script_dir/memory_check.sh" << 'EOF'
#!/bin/bash
# Memory check script for morphosis project

echo "Running memory check with Valgrind..."
valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes \
    --suppressions=/usr/local/share/valgrind/default.supp \
    ./morphosis "$@"
EOF
    
    # Create quick test script
    cat > "$script_dir/quick_test.sh" << 'EOF'
#!/bin/bash
# Quick test script for morphosis project

echo "Building and testing morphosis..."
make clean
make

if [ $? -eq 0 ]; then
    echo "Build successful! Running with default parameters..."
    ./morphosis -d
else
    echo "Build failed!"
    exit 1
fi
EOF
    
    # Make scripts executable
    chmod +x "$script_dir"/*.sh
    
    print_success "Development scripts created in $script_dir"
    print_status "Available scripts:"
    echo "  - debug_build.sh: Build debug version with AddressSanitizer"
    echo "  - profile_build.sh: Build profile version for gprof"
    echo "  - memory_check.sh: Run Valgrind memory check"
    echo "  - quick_test.sh: Build and test with default parameters"
}

# Function to create Makefile improvements
improve_makefile() {
    print_header "Improving Makefile"
    
    local makefile_path="cursor-reverse-hackathon/Makefile"
    
    if [ -f "$makefile_path" ]; then
        # Backup original Makefile
        cp "$makefile_path" "${makefile_path}.backup"
        print_success "Original Makefile backed up to ${makefile_path}.backup"
        
        # Add debug target to Makefile
        cat >> "$makefile_path" << 'EOF'

# Debug build target
debug: CFLAGS += -g -DDEBUG -fsanitize=address
debug: $(NAME)

# Profile build target
profile: CFLAGS += -pg -O2
profile: $(NAME)

# Address sanitizer build
asan: CFLAGS += -fsanitize=address -g -O0
asan: $(NAME)

# Clean debug artifacts
clean-debug:
	@rm -f morphosis_debug morphosis_prof gmon.out
	@rm -f *.dSYM

# Run with valgrind
valgrind: $(NAME)
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./$(NAME) -d

# Run with gdb
gdb: $(NAME)
	gdb ./$(NAME)

# Quick test
test: $(NAME)
	./$(NAME) -d

.PHONY: debug profile asan clean-debug valgrind gdb test
EOF
        
        print_success "Makefile improved with debug targets"
    else
        print_warning "Makefile not found at $makefile_path"
    fi
}

# Function to verify installation
verify_installation() {
    print_header "Verifying Installation"
    
    local tools=(
        "cmake" "git" "clang" "clang-format" "clang-tidy" 
        "valgrind" "gdb" "python3" "pip3"
    )
    
    local libs=(
        "glfw" "glew" "cglm" "openssl"
    )
    
    print_status "Checking tools..."
    for tool in "${tools[@]}"; do
        if command_exists "$tool"; then
            print_success "✓ $tool"
        else
            print_error "✗ $tool"
        fi
    done
    
    print_status "Checking libraries..."
    for lib in "${libs[@]}"; do
        if brew list "$lib" >/dev/null 2>&1; then
            print_success "✓ $lib"
        else
            print_error "✗ $lib"
        fi
    done
}

# Function to display usage information
display_usage() {
    print_header "Setup Complete - Usage Information"
    
    echo -e "${CYAN}Development Commands:${NC}"
    echo "  make debug          - Build debug version with AddressSanitizer"
    echo "  make profile        - Build profile version for gprof"
    echo "  make valgrind       - Run with Valgrind memory check"
    echo "  make gdb            - Run with GDB debugger"
    echo "  make test           - Quick build and test"
    
    echo -e "\n${CYAN}Aliases Available:${NC}"
    echo "  morphosis-debug     - Debug build command"
    echo "  morphosis-valgrind  - Valgrind memory check"
    echo "  morphosis-gdb       - GDB debugging"
    echo "  morphosis-build     - Clean build"
    echo "  morphosis-test      - Build and test"
    
    echo -e "\n${CYAN}Development Scripts:${NC}"
    echo "  ./dev_scripts/debug_build.sh    - Debug build"
    echo "  ./dev_scripts/profile_build.sh  - Profile build"
    echo "  ./dev_scripts/memory_check.sh   - Memory check"
    echo "  ./dev_scripts/quick_test.sh     - Quick test"
    
    echo -e "\n${CYAN}Next Steps:${NC}"
    echo "  1. Run 'source ~/.zshrc' to load new aliases"
    echo "  2. Navigate to your project directory"
    echo "  3. Run 'make debug' to build debug version"
    echo "  4. Run 'make valgrind' to check for memory issues"
    echo "  5. Use 'make gdb' for step-by-step debugging"
    
    echo -e "\n${CYAN}Project Structure:${NC}"
    echo "  - Source code: cursor-reverse-hackathon/srcs/"
    echo "  - Headers: cursor-reverse-hackathon/includes/"
    echo "  - Shaders: cursor-reverse-hackathon/shaders/"
    echo "  - Build: cursor-reverse-hackathon/ (run make here)"
}

# Main execution
main() {
    print_header "OpenGL Fractal Visualization Project - Development Tools Setup"
    
    print_status "Starting installation process..."
    
    # Check if we're on macOS
    if [[ "$OSTYPE" != "darwin"* ]]; then
        print_error "This script is designed for macOS. Please adapt for your system."
        exit 1
    fi
    
    # Install tools in order
    check_homebrew
    install_core_tools
    install_graphics_libraries
    install_additional_tools
    install_python_tools
    install_3d_tools
    create_aliases
    create_dev_scripts
    improve_makefile
    verify_installation
    display_usage
    
    print_success "Setup completed successfully!"
    print_warning "Please run 'source ~/.zshrc' to load the new aliases"
}

# Run main function
main "$@"
