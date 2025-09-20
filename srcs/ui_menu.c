#include "morphosis.h"

t_ui_menu					*init_ui_menu(void)
{
	t_ui_menu				*ui;

	printf("DEBUG: Starting UI Menu initialization...\n");
	
	if (!(ui = (t_ui_menu *)malloc(sizeof(t_ui_menu))))
		error(MALLOC_FAIL_ERR, NULL);

	ui->show_menu = 1;
	ui->menu_item = 0;
	memset(ui->input_text, 0, sizeof(ui->input_text));
	ui->input_params[0] = -0.2f;
	ui->input_params[1] = 0.8f;
	ui->input_params[2] = 0.0f;
	ui->input_params[3] = 0.0f;
	ui->input_step_size = 0.05f;
	ui->input_iterations = 6;
	ui->text_input_mode = 0;

	printf("DEBUG: UI Menu initialized successfully!\n");
	printf("DEBUG: show_menu = %d\n", ui->show_menu);
	return ui;
}

void						render_ui_menu(t_gl *gl, t_ui_menu *ui)
{
	if (!ui) {
		printf("ERROR: UI is NULL in render_ui_menu!\n");
		return;
	}
	
	static int				first_render = 1;
	static int				last_show_state = 0;
	
	// Only render when menu state changes or first time
	if (ui->show_menu != last_show_state || first_render)
	{
		printf("DEBUG: Rendering menu - show_menu=%d, last_show_state=%d, first_render=%d\n", 
			ui->show_menu, last_show_state, first_render);
		
		if (ui->show_menu)
		{
			printf("\n=== MORPHOSIS MENU ===\n");
			printf("Current fractal parameters:\n");
			printf("  Quaternion: (%.3f, %.3f, %.3f, %.3f)\n", 
				ui->input_params[0], ui->input_params[1], 
				ui->input_params[2], ui->input_params[3]);
			printf("  Step size: %.3f\n", ui->input_step_size);
			printf("  Iterations: %d\n", ui->input_iterations);
			
			if (ui->text_input_mode)
			{
				printf("  Text input: %s\n", ui->input_text);
			}
			
			printf("\nControls:\n");
			printf("  TAB - Toggle menu\n");
			printf("  F1 - Regenerate with current parameters\n");
			printf("  F2 - Text input mode\n");
			printf("  F3 - Parameter input mode\n");
			printf("  F4 - Reset to defaults\n");
			printf("  ESC - Exit\n");
			printf("  S - Export OBJ\n");
			printf("  R - Reset camera\n");
			printf("========================\n");
		}
		else
		{
			printf("\nMenu hidden. Press TAB to show menu.\n");
		}
		
		last_show_state = ui->show_menu;
		first_render = 0;
	}
}

void						handle_ui_input(GLFWwindow *window, t_ui_menu *ui, t_data *data)
{
	if (!ui) {
		printf("ERROR: UI is NULL in handle_ui_input!\n");
		return;
	}
	
	static int				last_tab = GLFW_RELEASE;
	static int				last_f1 = GLFW_RELEASE;
	static int				last_f2 = GLFW_RELEASE;
	static int				last_f3 = GLFW_RELEASE;
	static int				last_f4 = GLFW_RELEASE;
	
	int						current_tab = glfwGetKey(window, GLFW_KEY_TAB);
	int						current_f1 = glfwGetKey(window, GLFW_KEY_F1);
	int						current_f2 = glfwGetKey(window, GLFW_KEY_F2);
	int						current_f3 = glfwGetKey(window, GLFW_KEY_F3);
	int						current_f4 = glfwGetKey(window, GLFW_KEY_F4);
	
	// Toggle menu
	if (current_tab == GLFW_PRESS && last_tab == GLFW_RELEASE)
	{
		ui->show_menu = !ui->show_menu;
		printf("Menu %s\n", ui->show_menu ? "shown" : "hidden");
	}
	
	// Regenerate fractal
	if (current_f1 == GLFW_PRESS && last_f1 == GLFW_RELEASE)
	{
		printf("Regenerating fractal with current parameters...\n");
		regenerate_fractal(data);
	}
	
	// Text input mode
	if (current_f2 == GLFW_PRESS && last_f2 == GLFW_RELEASE)
	{
		ui->text_input_mode = 1;
		printf("Text input mode activated. Enter text: ");
		fflush(stdout);
	}
	
	// Parameter input mode
	if (current_f3 == GLFW_PRESS && last_f3 == GLFW_RELEASE)
	{
		ui->text_input_mode = 0;
		printf("Parameter input mode activated.\n");
		printf("Enter quaternion parameters (x y z w): ");
		fflush(stdout);
	}
	
	// Reset to defaults
	if (current_f4 == GLFW_PRESS && last_f4 == GLFW_RELEASE)
	{
		ui->input_params[0] = -0.2f;
		ui->input_params[1] = 0.8f;
		ui->input_params[2] = 0.0f;
		ui->input_params[3] = 0.0f;
		ui->input_step_size = 0.05f;
		ui->input_iterations = 6;
		memset(ui->input_text, 0, sizeof(ui->input_text));
		ui->text_input_mode = 0;
		printf("Reset to default parameters.\n");
	}
	
	// Handle text input
	if (ui->text_input_mode)
	{
		// Simple text input handling
		// In a real implementation, you'd use a proper text input system
		static int			text_entered = 0;
		if (!text_entered)
		{
			printf("Enter text for fractal generation: ");
			fflush(stdout);
			text_entered = 1;
		}
	}
	
	last_tab = current_tab;
	last_f1 = current_f1;
	last_f2 = current_f2;
	last_f3 = current_f3;
	last_f4 = current_f4;
}

void						regenerate_fractal(t_data *data)
{
	t_ui_menu				*ui = data->ui;
	
	// Update fractal parameters
	data->fract->julia->c.x = ui->input_params[0];
	data->fract->julia->c.y = ui->input_params[1];
	data->fract->julia->c.z = ui->input_params[2];
	data->fract->julia->c.w = ui->input_params[3];
	data->fract->step_size = ui->input_step_size;
	data->fract->julia->max_iter = ui->input_iterations;
	
	// Clean up old data
	if (data->vertexpos)
		free(data->vertexpos);
	if (data->vertexval)
		free(data->vertexval);
	if (data->triangles)
		free(data->triangles);
	
	// Regenerate fractal
	printf("Computing new fractal...\n");
	calculate_point_cloud(data);
	gl_retrieve_tris(data);
	clean_calcs(data);
	
	// Update OpenGL buffers
	createVBO(data->gl, data->gl->num_pts * sizeof(float), (GLfloat *)data->gl->tris);
	
	printf("Fractal regenerated successfully!\n");
}

void						process_text_input(t_data *data)
{
	t_ui_menu				*ui = data->ui;
	
	if (!ui->text_input_mode || strlen(ui->input_text) == 0)
		return;
	
	// Convert text to fractal parameters
	// This is a simplified version - you could use the existing poem.c logic
	float					hash[4] = {0.0f};
	int						len = strlen(ui->input_text);
	
	for (int i = 0; i < len; i++)
	{
		hash[i % 4] += (float)ui->input_text[i] / 128.0f;
	}
	
	// Normalize and set parameters
	for (int i = 0; i < 4; i++)
	{
		ui->input_params[i] = (hash[i] - 1.0f) * 2.0f; // Scale to [-2, 2]
	}
	
	printf("Text converted to parameters: (%.3f, %.3f, %.3f, %.3f)\n",
		ui->input_params[0], ui->input_params[1], 
		ui->input_params[2], ui->input_params[3]);
	
	// Regenerate fractal with new parameters
	regenerate_fractal(data);
	
	// Reset text input mode
	ui->text_input_mode = 0;
	memset(ui->input_text, 0, sizeof(ui->input_text));
}
