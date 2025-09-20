#include "morphosis.h"

void 						run_graphics(t_gl *gl, float3 max, float3 min, t_data *data)
{
	gl_scale_tris(gl, max, min);

	init_gl(gl);
	createVAO(gl);
	createVBO(gl, gl->num_pts * sizeof(float), (GLfloat *)gl->tris);

	makeShaderProgram(gl);
	gl_set_attrib_ptr(gl, "pos", 3,3, 0);
	gl_calc_transforms(gl);
	gl_render(gl, data);

	terminate_gl(gl);
}

void							gl_render(t_gl *gl, t_data *data)
{
	extern float yaw, pitch;  // Access mouse control variables
	extern float camera_radius;  // Access zoom control variable
	vec3					up;
	
	glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	while (!glfwWindowShouldClose(gl->window))
	{
		processInput(gl->window, gl);

		glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		// Calculate camera position orbiting around center
		vec3 cameraPos = {
			camera_radius * cos(glm_rad(yaw)) * cos(glm_rad(pitch)),
			camera_radius * sin(glm_rad(pitch)),
			camera_radius * sin(glm_rad(yaw)) * cos(glm_rad(pitch))
		};
		
		// Always look at center (0, 0, 0)
		vec3 center = {0.0f, 0.0f, 0.0f};
		
		// Calculate up vector
		vec3 worldUp = {0.0f, 1.0f, 0.0f};
		vec3 cameraDirection;
		glm_vec3_sub(center, cameraPos, cameraDirection);
		glm_vec3_normalize(cameraDirection);
		
		vec3 right;
		glm_vec3_cross(cameraDirection, worldUp, right);
		glm_vec3_normalize(right);
		
		glm_vec3_cross(right, cameraDirection, up);
		glm_vec3_normalize(up);

		// Update view matrix to look at center
		glm_lookat(cameraPos, center, up, gl->matrix->view_mat);
		glUniformMatrix4fv(gl->matrix->view, 1, GL_FALSE, (float *)gl->matrix->view_mat);

		// Keep model matrix identity (no auto-rotation)
		glm_mat4_identity(gl->matrix->model_mat);
		glUniformMatrix4fv(gl->matrix->model, 1, GL_FALSE, (float *)gl->matrix->model_mat);

		glDrawArrays(GL_TRIANGLES, 0, gl->num_pts);

		glfwSwapBuffers(gl->window);
		glfwPollEvents();
	}
}
