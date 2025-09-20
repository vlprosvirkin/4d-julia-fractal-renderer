#include "morphosis.h"
#include <GLFW/glfw3.h>
#include <string.h>
#include <math.h>

// Beautiful GUI drawing functions
void draw_beautiful_rect(float x, float y, float width, float height, 
                        float r, float g, float b, float a)
{
    glColor4f(r, g, b, a);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    glEnd();
}

void draw_beautiful_button(float x, float y, float width, float height, 
                          float r, float g, float b, int hover)
{
    // Shadow
    glColor4f(0.0f, 0.0f, 0.0f, 0.2f);
    glBegin(GL_QUADS);
    glVertex2f(x + 2, y + 2);
    glVertex2f(x + width + 2, y + 2);
    glVertex2f(x + width + 2, y + height + 2);
    glVertex2f(x + 2, y + height + 2);
    glEnd();
    
    // Button background
    float intensity = hover ? 1.1f : 1.0f;
    glColor3f(r * intensity, g * intensity, b * intensity);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    glEnd();
    
    // Button border
    glColor3f(r * 0.7f, g * 0.7f, b * 0.7f);
    glLineWidth(1.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    glEnd();
}

void draw_beautiful_panel(float x, float y, float width, float height)
{
    // Panel background
    glColor3f(0.95f, 0.95f, 0.98f);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    glEnd();
    
    // Panel border
    glColor3f(0.7f, 0.7f, 0.8f);
    glLineWidth(1.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    glEnd();
}

void draw_simple_number(float x, float y, float size, int number)
{
    // Draw a simple colored square with number
    float colors[][3] = {
        {1.0f, 0.0f, 0.0f}, // Red for 1
        {0.0f, 1.0f, 0.0f}, // Green for 2  
        {0.0f, 0.0f, 1.0f}, // Blue for 3
        {1.0f, 0.0f, 1.0f}  // Magenta for 4
    };
    
    if (number >= 1 && number <= 4) {
        // Draw colored square
        glColor3f(colors[number-1][0], colors[number-1][1], colors[number-1][2]);
        glBegin(GL_QUADS);
        glVertex2f(x, y);
        glVertex2f(x + size, y);
        glVertex2f(x + size, y + size);
        glVertex2f(x, y + size);
        glEnd();
        
        // Draw white border
        glColor3f(1.0f, 1.0f, 1.0f);
        glLineWidth(3.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(x, y);
        glVertex2f(x + size, y);
        glVertex2f(x + size, y + size);
        glVertex2f(x, y + size);
        glEnd();
    }
}

// Simple GUI application with separate windows
typedef struct {
    GLFWwindow *main_window;
    GLFWwindow *visualization_window;
    t_data *data;
    int show_visualization;
} t_gui_app;

// Create main GUI window
GLFWwindow* create_main_window(void)
{
    GLFWwindow* window = glfwCreateWindow(600, 500, "Morphosis Control Panel", NULL, NULL);
    if (!window) {
        printf("Failed to create main window\n");
        return NULL;
    }
    
    glfwMakeContextCurrent(window);
    glfwSetWindowPos(window, 100, 100);
    
    return window;
}

// Create visualization window
GLFWwindow* create_visualization_window(void)
{
    GLFWwindow* window = glfwCreateWindow(800, 600, "Morphosis Visualization", NULL, NULL);
    if (!window) {
        printf("Failed to create visualization window\n");
        return NULL;
    }
    
    glfwMakeContextCurrent(window);
    glfwSetWindowPos(window, 500, 100);
    
    // Set up mouse callbacks for camera control
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);
    
    return window;
}

// Run visualization in the given window
void run_visualization_in_window(GLFWwindow* window, t_data *data)
{
    if (!window || !data) return;
    
    // Make the visualization window current
    glfwMakeContextCurrent(window);
    
    // Initialize OpenGL for this window
    glEnable(GL_DEPTH_TEST);
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    
    // Set up the fractal data for rendering
    if (data->gl && data->gl->tris && data->gl->num_pts > 0) {
        // Create VAO and VBO for this window
        GLuint vao, vbo;
        glGenVertexArrays(1, &vao);
        glGenBuffers(1, &vbo);
        
        glBindVertexArray(vao);
        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, data->gl->num_pts * sizeof(float), data->gl->tris, GL_STATIC_DRAW);
        
        // Set up vertex attributes
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
        
        // Create shader program
        GLuint shaderProgram = create_simple_shader_program();
        
        // Set up matrices
        mat4 model, view, projection;
        glm_mat4_identity(model);
        glm_mat4_identity(view);
        glm_mat4_identity(projection);
        
        // Set up projection matrix
        glm_perspective(glm_rad(45.0f), 800.0f / 600.0f, 0.1f, 100.0f, projection);
        
        // Get uniform locations
        GLint modelLoc = glGetUniformLocation(shaderProgram, "model");
        GLint viewLoc = glGetUniformLocation(shaderProgram, "view");
        GLint projLoc = glGetUniformLocation(shaderProgram, "proj");
        
        // Main rendering loop for visualization window
        while (!glfwWindowShouldClose(window)) {
            // Handle input
            if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
                glfwSetWindowShouldClose(window, GLFW_TRUE);
            }
            
            // Clear screen
            glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
            
            // Update camera
            extern float yaw, pitch;
            float radius = 3.0f;
            vec3 cameraPos = {
                radius * cos(glm_rad(yaw)) * cos(glm_rad(pitch)),
                radius * sin(glm_rad(pitch)),
                radius * sin(glm_rad(yaw)) * cos(glm_rad(pitch))
            };
            
            vec3 center = {0.0f, 0.0f, 0.0f};
            vec3 up = {0.0f, 1.0f, 0.0f};
            glm_lookat(cameraPos, center, up, view);
            
            // Use shader program
            glUseProgram(shaderProgram);
            
            // Set uniforms
            glUniformMatrix4fv(modelLoc, 1, GL_FALSE, (float*)model);
            glUniformMatrix4fv(viewLoc, 1, GL_FALSE, (float*)view);
            glUniformMatrix4fv(projLoc, 1, GL_FALSE, (float*)projection);
            
            // Draw the fractal
            glBindVertexArray(vao);
            glDrawArrays(GL_TRIANGLES, 0, data->gl->num_pts);
            
            // Render GUI overlay
            render_visualization_gui(window, data);
            
            // Swap buffers and poll events
            glfwSwapBuffers(window);
            glfwPollEvents();
        }
        
        // Cleanup
        glDeleteVertexArrays(1, &vao);
        glDeleteBuffers(1, &vbo);
        glDeleteProgram(shaderProgram);
    }
}

// Create a simple shader program for visualization
GLuint create_simple_shader_program(void)
{
    // Vertex shader source
    const char* vertexShaderSource = 
        "#version 150 core\n"
        "in vec3 pos;\n"
        "uniform mat4 model;\n"
        "uniform mat4 view;\n"
        "uniform mat4 proj;\n"
        "void main()\n"
        "{\n"
        "    gl_Position = proj * view * model * vec4(pos, 1.0);\n"
        "}\n";
    
    // Fragment shader source
    const char* fragmentShaderSource = 
        "#version 150 core\n"
        "out vec4 FragColor;\n"
        "void main()\n"
        "{\n"
        "    FragColor = vec4(0.878, 0.761, 0.176, 1.0);\n"
        "}\n";
    
    // Create and compile vertex shader
    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);
    
    // Create and compile fragment shader
    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);
    
    // Create shader program
    GLuint shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    
    // Clean up shaders
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
    
    return shaderProgram;
}

// Simple text rendering function using OpenGL
void render_text(const char* text, float x, float y, float scale, float r, float g, float b)
{
    // Simple bitmap font rendering using OpenGL
    // We'll use a basic approach with colored rectangles to simulate text
    
    glColor3f(r, g, b);
    glPointSize(scale);
    
    // For each character, draw a simple representation
    for (int i = 0; text[i] != '\0'; i++) {
        char c = text[i];
        float char_x = x + i * (scale * 8); // Character width
        
        // Draw simple character representations
        switch (c) {
            case 'V': // V
                glBegin(GL_LINES);
                glVertex2f(char_x, y);
                glVertex2f(char_x + scale * 2, y + scale * 6);
                glVertex2f(char_x + scale * 2, y + scale * 6);
                glVertex2f(char_x + scale * 4, y);
                glEnd();
                break;
            case 'S': // S
                glBegin(GL_LINES);
                glVertex2f(char_x + scale * 4, y);
                glVertex2f(char_x, y);
                glVertex2f(char_x, y);
                glVertex2f(char_x, y + scale * 3);
                glVertex2f(char_x, y + scale * 3);
                glVertex2f(char_x + scale * 4, y + scale * 3);
                glVertex2f(char_x + scale * 4, y + scale * 3);
                glVertex2f(char_x + scale * 4, y + scale * 6);
                glVertex2f(char_x + scale * 4, y + scale * 6);
                glVertex2f(char_x, y + scale * 6);
                glEnd();
                break;
            case 'U': // U
                glBegin(GL_LINES);
                glVertex2f(char_x, y);
                glVertex2f(char_x, y + scale * 4);
                glVertex2f(char_x, y + scale * 4);
                glVertex2f(char_x + scale * 4, y + scale * 4);
                glVertex2f(char_x + scale * 4, y + scale * 4);
                glVertex2f(char_x + scale * 4, y);
                glEnd();
                break;
            case 'A': // A
                glBegin(GL_LINES);
                glVertex2f(char_x, y + scale * 6);
                glVertex2f(char_x + scale * 2, y);
                glVertex2f(char_x + scale * 2, y);
                glVertex2f(char_x + scale * 4, y + scale * 6);
                glVertex2f(char_x + scale * 1, y + scale * 3);
                glVertex2f(char_x + scale * 3, y + scale * 3);
                glEnd();
                break;
            case 'L': // L
                glBegin(GL_LINES);
                glVertex2f(char_x, y);
                glVertex2f(char_x, y + scale * 6);
                glVertex2f(char_x, y + scale * 6);
                glVertex2f(char_x + scale * 4, y + scale * 6);
                glEnd();
                break;
            case 'I': // I
                glBegin(GL_LINES);
                glVertex2f(char_x + scale * 2, y);
                glVertex2f(char_x + scale * 2, y + scale * 6);
                glEnd();
                break;
            case 'Z': // Z
                glBegin(GL_LINES);
                glVertex2f(char_x, y);
                glVertex2f(char_x + scale * 4, y);
                glVertex2f(char_x + scale * 4, y);
                glVertex2f(char_x, y + scale * 6);
                glVertex2f(char_x, y + scale * 6);
                glVertex2f(char_x + scale * 4, y + scale * 6);
                glEnd();
                break;
            case 'E': // E
                glBegin(GL_LINES);
                glVertex2f(char_x, y);
                glVertex2f(char_x, y + scale * 6);
                glVertex2f(char_x, y);
                glVertex2f(char_x + scale * 4, y);
                glVertex2f(char_x, y + scale * 3);
                glVertex2f(char_x + scale * 3, y + scale * 3);
                glVertex2f(char_x, y + scale * 6);
                glVertex2f(char_x + scale * 4, y + scale * 6);
                glEnd();
                break;
            case 'R': // R
                glBegin(GL_LINES);
                glVertex2f(char_x, y);
                glVertex2f(char_x, y + scale * 6);
                glVertex2f(char_x, y);
                glVertex2f(char_x + scale * 3, y);
                glVertex2f(char_x + scale * 3, y);
                glVertex2f(char_x + scale * 3, y + scale * 3);
                glVertex2f(char_x + scale * 3, y + scale * 3);
                glVertex2f(char_x, y + scale * 3);
                glVertex2f(char_x + scale * 3, y + scale * 3);
                glVertex2f(char_x + scale * 4, y + scale * 6);
                glEnd();
                break;
            case 'G': // G
                glBegin(GL_LINES);
                glVertex2f(char_x + scale * 4, y + scale * 2);
                glVertex2f(char_x + scale * 3, y);
                glVertex2f(char_x + scale * 3, y);
                glVertex2f(char_x + scale * 1, y);
                glVertex2f(char_x + scale * 1, y);
                glVertex2f(char_x, y + scale * 3);
                glVertex2f(char_x, y + scale * 3);
                glVertex2f(char_x, y + scale * 6);
                glVertex2f(char_x, y + scale * 6);
                glVertex2f(char_x + scale * 4, y + scale * 6);
                glVertex2f(char_x + scale * 4, y + scale * 6);
                glVertex2f(char_x + scale * 4, y + scale * 4);
                glVertex2f(char_x + scale * 4, y + scale * 4);
                glVertex2f(char_x + scale * 2, y + scale * 4);
                glEnd();
                break;
            case 'N': // N
                glBegin(GL_LINES);
                glVertex2f(char_x, y);
                glVertex2f(char_x, y + scale * 6);
                glVertex2f(char_x, y);
                glVertex2f(char_x + scale * 4, y + scale * 6);
                glVertex2f(char_x + scale * 4, y + scale * 6);
                glVertex2f(char_x + scale * 4, y);
                glEnd();
                break;
            case 'T': // T
                glBegin(GL_LINES);
                glVertex2f(char_x, y);
                glVertex2f(char_x + scale * 4, y);
                glVertex2f(char_x + scale * 2, y);
                glVertex2f(char_x + scale * 2, y + scale * 6);
                glEnd();
                break;
            case 'F': // F
                glBegin(GL_LINES);
                glVertex2f(char_x, y);
                glVertex2f(char_x, y + scale * 6);
                glVertex2f(char_x, y);
                glVertex2f(char_x + scale * 4, y);
                glVertex2f(char_x, y + scale * 3);
                glVertex2f(char_x + scale * 3, y + scale * 3);
                glEnd();
                break;
            case 'X': // X
                glBegin(GL_LINES);
                glVertex2f(char_x, y);
                glVertex2f(char_x + scale * 4, y + scale * 6);
                glVertex2f(char_x + scale * 4, y);
                glVertex2f(char_x, y + scale * 6);
                glEnd();
                break;
            case 'P': // P
                glBegin(GL_LINES);
                glVertex2f(char_x, y);
                glVertex2f(char_x, y + scale * 6);
                glVertex2f(char_x, y);
                glVertex2f(char_x + scale * 3, y);
                glVertex2f(char_x + scale * 3, y);
                glVertex2f(char_x + scale * 3, y + scale * 3);
                glVertex2f(char_x + scale * 3, y + scale * 3);
                glVertex2f(char_x, y + scale * 3);
                glEnd();
                break;
            case 'O': // O
                glBegin(GL_LINES);
                glVertex2f(char_x + scale * 1, y);
                glVertex2f(char_x + scale * 3, y);
                glVertex2f(char_x + scale * 3, y);
                glVertex2f(char_x + scale * 4, y + scale * 1);
                glVertex2f(char_x + scale * 4, y + scale * 1);
                glVertex2f(char_x + scale * 4, y + scale * 5);
                glVertex2f(char_x + scale * 4, y + scale * 5);
                glVertex2f(char_x + scale * 3, y + scale * 6);
                glVertex2f(char_x + scale * 3, y + scale * 6);
                glVertex2f(char_x + scale * 1, y + scale * 6);
                glVertex2f(char_x + scale * 1, y + scale * 6);
                glVertex2f(char_x, y + scale * 5);
                glVertex2f(char_x, y + scale * 5);
                glVertex2f(char_x, y + scale * 1);
                glVertex2f(char_x, y + scale * 1);
                glVertex2f(char_x + scale * 1, y);
                glEnd();
                break;
            case 'B': // B
                glBegin(GL_LINES);
                glVertex2f(char_x, y);
                glVertex2f(char_x, y + scale * 6);
                glVertex2f(char_x, y);
                glVertex2f(char_x + scale * 3, y);
                glVertex2f(char_x + scale * 3, y);
                glVertex2f(char_x + scale * 4, y + scale * 1);
                glVertex2f(char_x + scale * 4, y + scale * 1);
                glVertex2f(char_x + scale * 4, y + scale * 2);
                glVertex2f(char_x + scale * 4, y + scale * 2);
                glVertex2f(char_x + scale * 3, y + scale * 3);
                glVertex2f(char_x + scale * 3, y + scale * 3);
                glVertex2f(char_x, y + scale * 3);
                glVertex2f(char_x + scale * 3, y + scale * 3);
                glVertex2f(char_x + scale * 4, y + scale * 4);
                glVertex2f(char_x + scale * 4, y + scale * 4);
                glVertex2f(char_x + scale * 4, y + scale * 5);
                glVertex2f(char_x + scale * 4, y + scale * 5);
                glVertex2f(char_x + scale * 3, y + scale * 6);
                glVertex2f(char_x + scale * 3, y + scale * 6);
                glVertex2f(char_x, y + scale * 6);
                glEnd();
                break;
            case 'J': // J
                glBegin(GL_LINES);
                glVertex2f(char_x + scale * 2, y);
                glVertex2f(char_x + scale * 4, y);
                glVertex2f(char_x + scale * 2, y);
                glVertex2f(char_x + scale * 2, y + scale * 4);
                glVertex2f(char_x + scale * 2, y + scale * 4);
                glVertex2f(char_x, y + scale * 6);
                glVertex2f(char_x, y + scale * 6);
                glVertex2f(char_x + scale * 1, y + scale * 6);
                glEnd();
                break;
            case 'C': // C
                glBegin(GL_LINES);
                glVertex2f(char_x + scale * 4, y + scale * 1);
                glVertex2f(char_x + scale * 3, y);
                glVertex2f(char_x + scale * 3, y);
                glVertex2f(char_x + scale * 1, y);
                glVertex2f(char_x + scale * 1, y);
                glVertex2f(char_x, y + scale * 1);
                glVertex2f(char_x, y + scale * 1);
                glVertex2f(char_x, y + scale * 5);
                glVertex2f(char_x, y + scale * 5);
                glVertex2f(char_x + scale * 1, y + scale * 6);
                glVertex2f(char_x + scale * 1, y + scale * 6);
                glVertex2f(char_x + scale * 3, y + scale * 6);
                glVertex2f(char_x + scale * 3, y + scale * 6);
                glVertex2f(char_x + scale * 4, y + scale * 5);
                glEnd();
                break;
            case 'M': // M
                glBegin(GL_LINES);
                glVertex2f(char_x, y);
                glVertex2f(char_x, y + scale * 6);
                glVertex2f(char_x, y);
                glVertex2f(char_x + scale * 2, y + scale * 3);
                glVertex2f(char_x + scale * 2, y + scale * 3);
                glVertex2f(char_x + scale * 4, y);
                glVertex2f(char_x + scale * 4, y);
                glVertex2f(char_x + scale * 4, y + scale * 6);
                glEnd();
                break;
            case 'D': // D
                glBegin(GL_LINES);
                glVertex2f(char_x, y);
                glVertex2f(char_x, y + scale * 6);
                glVertex2f(char_x, y);
                glVertex2f(char_x + scale * 3, y);
                glVertex2f(char_x + scale * 3, y);
                glVertex2f(char_x + scale * 4, y + scale * 1);
                glVertex2f(char_x + scale * 4, y + scale * 1);
                glVertex2f(char_x + scale * 4, y + scale * 5);
                glVertex2f(char_x + scale * 4, y + scale * 5);
                glVertex2f(char_x + scale * 3, y + scale * 6);
                glVertex2f(char_x + scale * 3, y + scale * 6);
                glVertex2f(char_x, y + scale * 6);
                glEnd();
                break;
            case 'H': // H
                glBegin(GL_LINES);
                glVertex2f(char_x, y);
                glVertex2f(char_x, y + scale * 6);
                glVertex2f(char_x, y + scale * 3);
                glVertex2f(char_x + scale * 4, y + scale * 3);
                glVertex2f(char_x + scale * 4, y);
                glVertex2f(char_x + scale * 4, y + scale * 6);
                glEnd();
                break;
            case 'Y': // Y
                glBegin(GL_LINES);
                glVertex2f(char_x, y);
                glVertex2f(char_x + scale * 2, y + scale * 3);
                glVertex2f(char_x + scale * 4, y);
                glVertex2f(char_x + scale * 2, y + scale * 3);
                glVertex2f(char_x + scale * 2, y + scale * 3);
                glVertex2f(char_x + scale * 2, y + scale * 6);
                glEnd();
                break;
            case 'W': // W
                glBegin(GL_LINES);
                glVertex2f(char_x, y);
                glVertex2f(char_x, y + scale * 6);
                glVertex2f(char_x, y + scale * 6);
                glVertex2f(char_x + scale * 2, y + scale * 3);
                glVertex2f(char_x + scale * 2, y + scale * 3);
                glVertex2f(char_x + scale * 4, y + scale * 6);
                glVertex2f(char_x + scale * 4, y + scale * 6);
                glVertex2f(char_x + scale * 4, y);
                glEnd();
                break;
            case ' ': // Space
                // Do nothing for space
                break;
            default:
                // For unknown characters, draw a simple rectangle
                glBegin(GL_QUADS);
                glVertex2f(char_x, y);
                glVertex2f(char_x + scale * 4, y);
                glVertex2f(char_x + scale * 4, y + scale * 6);
                glVertex2f(char_x, y + scale * 6);
                glEnd();
                break;
        }
    }
}

// Render simple GUI in main window
void render_main_gui(GLFWwindow* window, t_data *data)
{
    int width, height;
    glfwGetFramebufferSize(window, &width, &height);
    
    glViewport(0, 0, width, height);
    
    // Beautiful light theme background
    glClearColor(0.9f, 0.9f, 0.95f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    
    // Set up 2D rendering
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width, height, 0, -1, 1);
    
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glDisable(GL_DEPTH_TEST);
    
    // Simple beautiful panels
    draw_beautiful_panel(20, 20, width-40, 60);   // Title panel
    draw_beautiful_panel(30, 100, width-60, 200); // Main panel
    draw_beautiful_panel(30, 320, width-60, 120); // Control panel
    draw_beautiful_panel(30, 460, width-60, 60);  // Status panel
    
    // Beautiful control buttons with big numbers
    float button_width = (width - 100) / 2.0f;
    float button_height = 60.0f;
    
    // Button 1: Launch Visualization (Red)
    draw_beautiful_button(50, 340, button_width, button_height, 0.8f, 0.2f, 0.2f, 0);
    draw_simple_number(50 + button_width/2 - 20, 350, 40, 1);
    
    // Button 2: Regenerate Fractal (Green)
    draw_beautiful_button(60 + button_width, 340, button_width, button_height, 0.2f, 0.8f, 0.2f, 0);
    draw_simple_number(60 + button_width + button_width/2 - 20, 350, 40, 2);
    
    // Button 3: Export OBJ (Blue)
    draw_beautiful_button(50, 420, button_width, button_height, 0.2f, 0.2f, 0.8f, 0);
    draw_simple_number(50 + button_width/2 - 20, 430, 40, 3);
    
    // Button 4: Reset Parameters (Magenta)
    draw_beautiful_button(60 + button_width, 420, button_width, button_height, 0.8f, 0.2f, 0.8f, 0);
    draw_simple_number(60 + button_width + button_width/2 - 20, 430, 40, 4);
    
    // Status indicator
    glColor3f(0.0f, 0.8f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(50, 500);
    glVertex2f(80, 500);
    glVertex2f(80, 520);
    glVertex2f(50, 520);
    glEnd();
    
    // Display current parameter values
    if (data && data->ui) {
        char param_text[512];
        snprintf(param_text, sizeof(param_text), 
            "Current Parameters:\nQuaternion: (%.3f, %.3f, %.3f, %.3f)\nStep Size: %.3f | Iterations: %d",
            data->ui->input_params[0], data->ui->input_params[1],
            data->ui->input_params[2], data->ui->input_params[3],
            data->ui->input_step_size, data->ui->input_iterations);
        
        // Print to console for now (text rendering would need font system)
        static int values_printed = 0;
        if (!values_printed) {
            printf("\n=== MORPHOSIS 4D FRACTAL GUI ===\n");
            printf("Simple and clear interface!\n");
            printf("\nCurrent Parameters:\n");
            printf("Quaternion: (%.3f, %.3f, %.3f, %.3f)\n", 
                   data->ui->input_params[0], data->ui->input_params[1],
                   data->ui->input_params[2], data->ui->input_params[3]);
            printf("Step Size: %.3f\n", data->ui->input_step_size);
            printf("Iterations: %d\n", data->ui->input_iterations);
            printf("\nControls:\n");
            printf("Press 1 (Red button) - Launch 3D Visualization\n");
            printf("Press 2 (Green button) - Regenerate Fractal\n");
            printf("Press 3 (Blue button) - Export OBJ File\n");
            printf("Press 4 (Magenta button) - Reset Parameters\n");
            printf("Press ESC - Exit\n");
            printf("=====================================\n");
            values_printed = 1;
        }
    }
    
    // Render text labels on buttons
    glLineWidth(2.0f);
    
    // Button 1 text: "VISUALIZE"
    render_text("VISUALIZE", 30, 60, 2.0f, 1.0f, 1.0f, 1.0f);
    
    // Button 2 text: "REGENERATE"
    render_text("REGENERATE", 210, 60, 2.0f, 1.0f, 1.0f, 1.0f);
    
    // Button 3 text: "EXPORT"
    render_text("EXPORT", 30, 105, 2.0f, 1.0f, 1.0f, 1.0f);
    
    // Button 4 text: "RESET"
    render_text("RESET", 210, 105, 2.0f, 1.0f, 1.0f, 1.0f);
    
    glLineWidth(1.0f);
    
    // Print button labels to console for reference
    static int labels_printed = 0;
    if (!labels_printed) {
        printf("\n=== MORPHOSIS CONTROL PANEL ===\n");
        printf("Button 1 (Blue + White): VISUALIZE - Open 3D Window\n");
        printf("Button 2 (Green + White): REGENERATE - New Fractal\n");
        printf("Button 3 (Orange + White): EXPORT - Save OBJ File\n");
        printf("Button 4 (Purple + White): RESET - Reset Camera\n");
        printf("Green Square: Status Indicator\n");
        printf("================================\n\n");
        labels_printed = 1;
    }
    
    glfwSwapBuffers(window);
}

// Render simple GUI overlay in visualization window
void render_visualization_gui(GLFWwindow* window, t_data *data)
{
    int width, height;
    glfwGetFramebufferSize(window, &width, &height);
    
    // Save current OpenGL state
    glPushAttrib(GL_ALL_ATTRIB_BITS);
    glPushMatrix();
    
    // Set up 2D orthographic projection for overlay
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0, width, height, 0, -1, 1);
    
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    
    // Disable depth testing for overlay
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    // Render info panel at top
    glColor4f(0.0f, 0.0f, 0.0f, 0.7f);
    glBegin(GL_QUADS);
    glVertex2f(0, 0);
    glVertex2f(width, 0);
    glVertex2f(width, 60);
    glVertex2f(0, 60);
    glEnd();
    
    // Render status indicators
    glColor4f(0.0f, 1.0f, 0.0f, 0.8f);
    glBegin(GL_QUADS);
    glVertex2f(10, 10);
    glVertex2f(30, 10);
    glVertex2f(30, 30);
    glVertex2f(10, 30);
    glEnd();
    
    // Render camera info
    extern float yaw, pitch;
    glColor4f(1.0f, 1.0f, 1.0f, 0.8f);
    glBegin(GL_QUADS);
    glVertex2f(40, 10);
    glVertex2f(200, 10);
    glVertex2f(200, 30);
    glVertex2f(40, 30);
    glEnd();
    
    // Render controls info
    glColor4f(0.5f, 0.5f, 1.0f, 0.8f);
    glBegin(GL_QUADS);
    glVertex2f(210, 10);
    glVertex2f(400, 10);
    glVertex2f(400, 30);
    glVertex2f(210, 30);
    glEnd();
    
    // Render close button
    glColor4f(1.0f, 0.2f, 0.2f, 0.8f);
    glBegin(GL_QUADS);
    glVertex2f(width - 50, 10);
    glVertex2f(width - 10, 10);
    glVertex2f(width - 10, 30);
    glVertex2f(width - 50, 30);
    glEnd();
    
    // Render text labels in overlay
    glLineWidth(1.5f);
    
    // Status text
    render_text("STATUS", 35, 15, 1.5f, 0.0f, 0.0f, 0.0f);
    
    // Camera info text
    render_text("CAMERA", 45, 15, 1.5f, 0.0f, 0.0f, 0.0f);
    
    // Controls text
    render_text("CONTROLS", 215, 15, 1.5f, 0.0f, 0.0f, 0.0f);
    
    // Close text
    render_text("CLOSE", width - 45, 15, 1.5f, 1.0f, 1.0f, 1.0f);
    
    glLineWidth(1.0f);
    
    // Restore OpenGL state
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
    glPopAttrib();
    
    // Print overlay info to console
    static int overlay_printed = 0;
    if (!overlay_printed) {
        printf("\n=== VISUALIZATION WINDOW OVERLAY ===\n");
        printf("Green Square: Status (Active)\n");
        printf("White Area: Camera Info (Yaw: %.1f, Pitch: %.1f)\n", yaw, pitch);
        printf("Blue Area: Controls (Mouse: Rotate, Wheel: Zoom, R: Reset)\n");
        printf("Red Area: Close Window (ESC or close button)\n");
        printf("=====================================\n\n");
        overlay_printed = 1;
    }
}

// Regenerate fractal with new parameters
void regenerate_fractal_with_params(t_data *data)
{
    if (!data || !data->ui) return;
    
    printf("Regenerating fractal with new parameters...\n");
    printf("Quaternion: (%.3f, %.3f, %.3f, %.3f)\n", 
           data->ui->input_params[0], data->ui->input_params[1], 
           data->ui->input_params[2], data->ui->input_params[3]);
    printf("Step size: %.3f, Iterations: %d\n", 
           data->ui->input_step_size, data->ui->input_iterations);
    
    // Update fractal parameters
    data->fract->julia->c.x = data->ui->input_params[0];
    data->fract->julia->c.y = data->ui->input_params[1];
    data->fract->julia->c.z = data->ui->input_params[2];
    data->fract->julia->c.w = data->ui->input_params[3];
    data->fract->step_size = data->ui->input_step_size;
    data->fract->julia->max_iter = data->ui->input_iterations;
    
    // Regenerate fractal data
    calculate_point_cloud(data);
    gl_retrieve_tris(data);
    clean_calcs(data);
    
    printf("Fractal regenerated successfully!\n");
}

// Handle parameter input
void handle_parameter_input(GLFWwindow* window, t_data *data)
{
    if (!data || !data->ui) return;
    
    static int last_q_state = 0;
    static int last_s_state = 0;
    static int last_i_state = 0;
    static int last_r_state = 0;
    
    // Q key - cycle through quaternion parameters
    int current_q_state = glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS;
    if (current_q_state && !last_q_state) {
        data->ui->text_input_mode = (data->ui->text_input_mode + 1) % 4;
        printf("Input mode: Quaternion component %d (Q.x=%d, Q.y=%d, Q.z=%d, Q.w=%d)\n", 
               data->ui->text_input_mode, 
               data->ui->text_input_mode == 0, data->ui->text_input_mode == 1,
               data->ui->text_input_mode == 2, data->ui->text_input_mode == 3);
    }
    last_q_state = current_q_state;
    
    // S key - step size input mode
    int current_s_state = glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS;
    if (current_s_state && !last_s_state) {
        data->ui->text_input_mode = 4;
        printf("Input mode: Step size (current: %.3f)\n", data->ui->input_step_size);
    }
    last_s_state = current_s_state;
    
    // I key - iterations input mode
    int current_i_state = glfwGetKey(window, GLFW_KEY_I) == GLFW_PRESS;
    if (current_i_state && !last_i_state) {
        data->ui->text_input_mode = 5;
        printf("Input mode: Iterations (current: %d)\n", data->ui->input_iterations);
    }
    last_i_state = current_i_state;
    
    // R key - reset to default parameters
    int current_r_state = glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS;
    if (current_r_state && !last_r_state) {
        data->ui->input_params[0] = -0.2f;  // qx
        data->ui->input_params[1] = 0.8f;   // qy
        data->ui->input_params[2] = 0.0f;   // qz
        data->ui->input_params[3] = 0.0f;   // qw
        data->ui->input_step_size = 0.05f;
        data->ui->input_iterations = 6;
        printf("Parameters reset to defaults: step=%.3f, q=(%.3f,%.3f,%.3f,%.3f), iter=%d\n",
               data->ui->input_step_size, data->ui->input_params[0], data->ui->input_params[1],
               data->ui->input_params[2], data->ui->input_params[3], data->ui->input_iterations);
    }
    last_r_state = current_r_state;
}

// Handle input for main window
void handle_main_input(GLFWwindow* window, t_data *data, int *show_visualization)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
    
    // Handle parameter input
    handle_parameter_input(window, data);
    
    static int last_key1_state = 0;
    int current_key1_state = glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS;
    
    if (current_key1_state && !last_key1_state) {
        printf("Launching visualization with custom parameters...\n");
        // Launch visualization with custom parameters
        char command[512];
        if (data && data->ui) {
            snprintf(command, sizeof(command), 
                "./morphosis %.3f %.3f %.3f %.3f %.3f &",
                data->ui->input_step_size,
                data->ui->input_params[0],  // qx
                data->ui->input_params[1],  // qy  
                data->ui->input_params[2],  // qz
                data->ui->input_params[3]   // qw
            );
            printf("Command: %s\n", command);
            system(command);
        } else {
            system("./morphosis -d &");
        }
        printf("Visualization launched in background\n");
    }
    last_key1_state = current_key1_state;
    
    if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS) {
        printf("Regenerating fractal with current parameters...\n");
        regenerate_fractal_with_params(data);
    }
    
    if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS) {
        printf("Exporting OBJ...\n");
        if (data && data->gl && data->gl->tris && data->gl->num_pts > 0) {
            printf("Exporting fractal to fractal.obj...\n");
            export_obj(data);
            printf("Export completed!\n");
        } else {
            printf("Error: No fractal data to export\n");
        }
    }
    
    if (glfwGetKey(window, GLFW_KEY_4) == GLFW_PRESS) {
        printf("Resetting camera...\n");
        extern float yaw, pitch;
        yaw = 0.0f;
        pitch = 0.0f;
    }
}

// Main GUI application
int run_gui_app(t_data *data)
{
    t_gui_app app = {0};
    app.data = data;
    app.show_visualization = 0;
    
    // Initialize GLFW
    if (!glfwInit()) {
        printf("Failed to initialize GLFW\n");
        return -1;
    }
    
    // Create main window
    app.main_window = create_main_window();
    if (!app.main_window) {
        glfwTerminate();
        return -1;
    }
    
    printf("=== MORPHOSIS GUI APPLICATION ===\n");
    printf("Main window created. Parameter Input:\n");
    printf("Q - Cycle through quaternion components (Q.x, Q.y, Q.z, Q.w)\n");
    printf("S - Set step size (0.01-0.1)\n");
    printf("I - Set iterations (3-20)\n");
    printf("R - Reset to default parameters\n");
    printf("\nControls:\n");
    printf("1 - Launch Visualization with custom parameters\n");
    printf("2 - Regenerate Fractal\n");
    printf("3 - Export OBJ\n");
    printf("4 - Reset Camera\n");
    printf("ESC - Exit\n");
    printf("\nExample: ./morphosis 0.05 -0.2 0.8 0.0 0.0\n");
    printf("===============================\n");
    
    // Main loop
    while (!glfwWindowShouldClose(app.main_window)) {
        // Handle main window
        glfwMakeContextCurrent(app.main_window);
        handle_main_input(app.main_window, data, &app.show_visualization);
        render_main_gui(app.main_window, data);
        
        glfwPollEvents();
    }
    
    // Cleanup
    if (app.visualization_window) {
        glfwDestroyWindow(app.visualization_window);
    }
    glfwDestroyWindow(app.main_window);
    glfwTerminate();
    
    return 0;
}
