#include "morphosis.h"

void 						framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
	(void)window;  // Suppress unused parameter warning
	glViewport(0, 0, width, height);
}

// Mouse control variables
static double lastX = 400, lastY = 300;
float yaw = 0.0f, pitch = 0.0f;
static bool firstMouse = true;

void mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
	if (firstMouse)
	{
		lastX = xpos;
		lastY = ypos;
		firstMouse = false;
	}

	float xoffset = xpos - lastX;
	float yoffset = lastY - ypos; // Reversed since y-coordinates go from bottom to top
	lastX = xpos;
	lastY = ypos;

	float sensitivity = 0.1f;
	xoffset *= sensitivity;
	yoffset *= sensitivity;

	yaw += xoffset;
	pitch += yoffset;

	// Constrain pitch
	if (pitch > 89.0f)
		pitch = 89.0f;
	if (pitch < -89.0f)
		pitch = -89.0f;
}

// Global radius variable for zoom control
float camera_radius = 3.0f;

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
	(void)window;
	(void)xoffset;
	
	// Zoom in/out with mouse wheel
	camera_radius -= (float)yoffset * 0.5f;
	
	// Constrain radius to reasonable limits
	if (camera_radius < 1.0f)
		camera_radius = 1.0f;
	if (camera_radius > 10.0f)
		camera_radius = 10.0f;
}

void 						processInput(GLFWwindow *window, t_gl *gl)
{
	static int last_s_state = GLFW_RELEASE;
	static int last_r_state = GLFW_RELEASE;
	
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(window, GL_TRUE);
	
	// Export with S key (only on key press, not hold)
	int current_s_state = glfwGetKey(window, GLFW_KEY_S);
	if (current_s_state == GLFW_PRESS && last_s_state == GLFW_RELEASE)
	{
		printf("Exporting fractal to OBJ file...\n");
		gl->export = 1;
		glfwSetWindowShouldClose(window, GL_TRUE);
	}
	last_s_state = current_s_state;
	
	// Reset camera with R key (only on key press, not hold)
	int current_r_state = glfwGetKey(window, GLFW_KEY_R);
	if (current_r_state == GLFW_PRESS && last_r_state == GLFW_RELEASE)
	{
		printf("Resetting camera...\n");
		yaw = 0.0f;
		pitch = 0.0f;
		camera_radius = 3.0f;
		firstMouse = true;
	}
	last_r_state = current_r_state;
}

void 						init_gl(t_gl *gl)
{
	printf("DEBUG: Initializing OpenGL...\n");
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
	glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);
	glfwWindowHint(GLFW_DEPTH_BITS, 24);
	glfwWindowHint(GLFW_STENCIL_BITS, 8);

	printf("DEBUG: Creating GLFW window (%dx%d)...\n", SRC_WIDTH, SRC_HEIGHT);
	gl->window = glfwCreateWindow(SRC_WIDTH, SRC_HEIGHT, "Morphosis", NULL, NULL);
	if (!gl->window)
	{
		printf("ERROR: Failed to create GLFW window\n");
		glfwTerminate();
		exit (1);
	}
	printf("DEBUG: GLFW window created successfully\n");
	
	glfwMakeContextCurrent(gl->window);
	printf("DEBUG: OpenGL context made current\n");
	
	glewExperimental = GL_TRUE;
	GLenum glew_result = glewInit();
	if (glew_result != GLEW_OK) {
		printf("ERROR: Failed to initialize GLEW: %s\n", glewGetErrorString(glew_result));
		glfwTerminate();
		exit(1);
	}
	printf("DEBUG: GLEW initialized successfully\n");
	
	glfwSetFramebufferSizeCallback(gl->window, framebuffer_size_callback);
	glfwSetCursorPosCallback(gl->window, mouse_callback);
	glfwSetScrollCallback(gl->window, scroll_callback);
	glfwSetInputMode(gl->window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
	glEnable(GL_DEPTH_TEST);
	printf("DEBUG: OpenGL initialization completed\n");
}

void 						terminate_gl(t_gl *gl)
{
	// Check if VAO functions are available before calling
	if (glDeleteVertexArrays && gl->vao != 0) {
		glDeleteVertexArrays(1, &gl->vao);
	}
	glDeleteBuffers(1, &gl->vbo);
	glDeleteProgram(gl->shaderProgram);
	glfwTerminate();
}
