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

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
	// Zoom functionality can be added here
	(void)window;
	(void)xoffset;
	(void)yoffset;
}

void 						processInput(GLFWwindow *window, t_gl *gl)
{
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(window, GL_TRUE);
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
	{
		gl->export = 1;
		glfwSetWindowShouldClose(window, GL_TRUE);
	}
	
	// Reset camera with R key
	if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS)
	{
		yaw = 0.0f;
		pitch = 0.0f;
		firstMouse = true;
	}
}

void 						init_gl(t_gl *gl)
{
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
	glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);
	glfwWindowHint(GLFW_DEPTH_BITS, 24);
	glfwWindowHint(GLFW_STENCIL_BITS, 8);

	gl->window = glfwCreateWindow(SRC_WIDTH, SRC_HEIGHT, "Morphosis", NULL, NULL);
	glfwMakeContextCurrent(gl->window);
	glewExperimental = GL_TRUE;
	glewInit();
	if (!gl->window)
	{
		printf("Failed to create GLFW window\n");
		glfwTerminate();
		exit (1);
	}
	glfwSetFramebufferSizeCallback(gl->window, framebuffer_size_callback);
	glfwSetCursorPosCallback(gl->window, mouse_callback);
	glfwSetScrollCallback(gl->window, scroll_callback);
	glfwSetInputMode(gl->window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
	glEnable(GL_DEPTH_TEST);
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
