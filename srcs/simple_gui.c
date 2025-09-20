#include "morphosis.h"

// Simple GUI rendering functions using OpenGL
void render_simple_gui(t_gl *gl, t_ui_menu *ui)
{
    if (!ui || !ui->show_menu) return;
    
    // Get window dimensions
    int width, height;
    glfwGetWindowSize(gl->window, &width, &height);
    
    // Create a simple text-based menu overlay at the top of the window
    // This will be rendered as a semi-transparent overlay
    
    // Save current state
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
    
    // Render menu bar background at the top
    float menu_vertices[] = {
        0, 0, 0,
        width, 0, 0,
        width, 80, 0,
        0, 80, 0
    };
    
    // Create VBO for menu bar
    GLuint menu_vbo;
    glGenBuffers(1, &menu_vbo);
    glBindBuffer(GL_ARRAY_BUFFER, menu_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(menu_vertices), menu_vertices, GL_STATIC_DRAW);
    
    // Set up vertex attributes
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
    
    // Render menu bar background - dark semi-transparent
    glColor4f(0.1f, 0.1f, 0.1f, 0.8f);
    glDrawArrays(GL_QUADS, 0, 4);
    
    // Render menu items as colored rectangles
    // File menu
    float file_vertices[] = {
        10, 10, 0,
        80, 10, 0,
        80, 30, 0,
        10, 30, 0
    };
    glBufferData(GL_ARRAY_BUFFER, sizeof(file_vertices), file_vertices, GL_STATIC_DRAW);
    glColor4f(0.2f, 0.4f, 0.8f, 0.9f);
    glDrawArrays(GL_QUADS, 0, 4);
    
    // Edit menu
    float edit_vertices[] = {
        90, 10, 0,
        150, 10, 0,
        150, 30, 0,
        90, 30, 0
    };
    glBufferData(GL_ARRAY_BUFFER, sizeof(edit_vertices), edit_vertices, GL_STATIC_DRAW);
    glColor4f(0.8f, 0.4f, 0.2f, 0.9f);
    glDrawArrays(GL_QUADS, 0, 4);
    
    // View menu
    float view_vertices[] = {
        160, 10, 0,
        220, 10, 0,
        220, 30, 0,
        160, 30, 0
    };
    glBufferData(GL_ARRAY_BUFFER, sizeof(view_vertices), view_vertices, GL_STATIC_DRAW);
    glColor4f(0.2f, 0.8f, 0.4f, 0.9f);
    glDrawArrays(GL_QUADS, 0, 4);
    
    // Help menu
    float help_vertices[] = {
        230, 10, 0,
        290, 10, 0,
        290, 30, 0,
        230, 30, 0
    };
    glBufferData(GL_ARRAY_BUFFER, sizeof(help_vertices), help_vertices, GL_STATIC_DRAW);
    glColor4f(0.8f, 0.2f, 0.8f, 0.9f);
    glDrawArrays(GL_QUADS, 0, 4);
    
    // Status bar
    float status_vertices[] = {
        0, 50, 0,
        width, 50, 0,
        width, 80, 0,
        0, 80, 0
    };
    glBufferData(GL_ARRAY_BUFFER, sizeof(status_vertices), status_vertices, GL_STATIC_DRAW);
    glColor4f(0.0f, 0.0f, 0.0f, 0.7f);
    glDrawArrays(GL_QUADS, 0, 4);
    
    // Status indicator
    float indicator_vertices[] = {
        10, 60, 0,
        30, 60, 0,
        30, 70, 0,
        10, 70, 0
    };
    glBufferData(GL_ARRAY_BUFFER, sizeof(indicator_vertices), indicator_vertices, GL_STATIC_DRAW);
    glColor4f(0.0f, 1.0f, 0.0f, 1.0f);
    glDrawArrays(GL_QUADS, 0, 4);
    
    // Clean up
    glDisableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glDeleteBuffers(1, &menu_vbo);
    
    // Restore state
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
    glPopAttrib();
    
    // Also print to console for feedback
    static int frame_count = 0;
    frame_count++;
    if (frame_count % 60 == 0) {
        printf("Menu bar rendered: %dx%d, menu items visible\n", width, height);
    }
}

void handle_simple_gui_input(GLFWwindow *window, t_ui_menu *ui, t_data *data)
{
    if (!ui) return;
    
    static int last_tab = GLFW_RELEASE;
    static int last_f1 = GLFW_RELEASE;
    static int last_f2 = GLFW_RELEASE;
    static int last_f3 = GLFW_RELEASE;
    static int last_f4 = GLFW_RELEASE;
    static int last_s = GLFW_RELEASE;
    static int last_r = GLFW_RELEASE;
    
    int current_tab = glfwGetKey(window, GLFW_KEY_TAB);
    int current_f1 = glfwGetKey(window, GLFW_KEY_F1);
    int current_f2 = glfwGetKey(window, GLFW_KEY_F2);
    int current_f3 = glfwGetKey(window, GLFW_KEY_F3);
    int current_f4 = glfwGetKey(window, GLFW_KEY_F4);
    int current_s = glfwGetKey(window, GLFW_KEY_S);
    int current_r = glfwGetKey(window, GLFW_KEY_R);
    
    // Toggle menu
    if (current_tab == GLFW_PRESS && last_tab == GLFW_RELEASE)
    {
        ui->show_menu = !ui->show_menu;
        printf("Menu %s\n", ui->show_menu ? "shown" : "hidden");
    }
    
    // File menu (F1) - Regenerate Fractal
    if (current_f1 == GLFW_PRESS && last_f1 == GLFW_RELEASE)
    {
        printf("📁 File: Regenerating fractal with current parameters...\n");
        regenerate_fractal(data);
    }
    
    // Edit menu (F2) - Change Parameters
    if (current_f2 == GLFW_PRESS && last_f2 == GLFW_RELEASE)
    {
        printf("✏️  Edit: Parameter change mode activated\n");
        printf("Current: Quat(%.2f,%.2f,%.2f,%.2f) Step:%.3f Iter:%d\n",
               ui->input_params[0], ui->input_params[1], 
               ui->input_params[2], ui->input_params[3],
               ui->input_step_size, ui->input_iterations);
    }
    
    // View menu (F3) - Camera Controls
    if (current_f3 == GLFW_PRESS && last_f3 == GLFW_RELEASE)
    {
        printf("👁️  View: Camera controls activated\n");
        printf("Mouse: Rotate camera | R: Reset camera | Scroll: Zoom\n");
    }
    
    // Help menu (F4) - Show Help
    if (current_f4 == GLFW_PRESS && last_f4 == GLFW_RELEASE)
    {
        printf("❓ Help: Available controls\n");
        printf("TAB: Toggle menu | F1: Regenerate | F2: Parameters | F3: View | F4: Help\n");
        printf("S: Export OBJ | R: Reset camera | Mouse: Rotate | Scroll: Zoom\n");
    }
    
    // Export OBJ (S)
    if (current_s == GLFW_PRESS && last_s == GLFW_RELEASE)
    {
        printf("💾 Exporting fractal to OBJ file...\n");
        data->gl->export = 1;
    }
    
    // Reset Camera (R)
    if (current_r == GLFW_PRESS && last_r == GLFW_RELEASE)
    {
        printf("📷 Resetting camera to default position\n");
        extern float yaw, pitch;
        yaw = 0.0f;
        pitch = 0.0f;
    }
    
    last_tab = current_tab;
    last_f1 = current_f1;
    last_f2 = current_f2;
    last_f3 = current_f3;
    last_f4 = current_f4;
    last_s = current_s;
    last_r = current_r;
}
