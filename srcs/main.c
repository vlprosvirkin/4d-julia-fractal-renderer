#include "morphosis.h"

static t_data 						*get_args(int argv, char **argc)
{
	t_data					*data;
	float 					s_size;
	int						iter;
	float4 					q;
	t_mat_conv_data			mat;

	data = NULL;
	if (argv == 1)
		error(NO_ARG_ERR, NULL);
	if (argv != 6)
	{
        if (argv == 2 && !(strcmp(argc[1], "-d")))
		{
			data = init_data();
			return data;
		}
            else if (argv == 2 && !(strcmp(argc[1], "-ui")))
    		{
    			data = init_data();
    			printf("=== CONSOLE UI MODE ===\n");
    			printf("UI Menu initialized!\n");
    			render_ui_menu(NULL, data->ui);
    			printf("\nPress any key to continue...\n");
    			getchar();
    			return data;
    		}
            else if (argv == 2 && !(strcmp(argc[1], "-gui")))
    		{
    			data = init_data();
    			printf("=== GUI APPLICATION MODE ===\n");
    			calculate_point_cloud(data);
    			gl_retrieve_tris(data);
    			clean_calcs(data);
    			run_gui_app(data);
    			clean_up(data);
    			return NULL;
    		}
        else if (argv == 3 && !(strcmp(argc[1], "-m")))
		{
			process_matrix(argc[2], &mat, MATRIX);
			data = init_data();
			data->fract->step_size = mat.step_size;
			data->fract->julia->c = mat.q;
			data->fract->julia->max_iter = mat.iter;
			return data;
		}
        else if (argv == 3 && !(strcmp(argc[1], "-p")))
		{
			process_matrix(argc[2], &mat, POEM);
			data = init_data();
			data->fract->step_size = mat.step_size;
			data->fract->julia->c = mat.q;
			data->fract->julia->max_iter = mat.iter;
			return data;
		}
		error(ARGS_ERR, NULL);
	}
	if ((s_size = (float)strtod(argc[1], NULL)) < 0.00001 || s_size > 1)
		s_size = s_size_warning(s_size);

	printf(ASK_ITER);
	if (fscanf(stdin, "%d", &iter) != 1 || iter <= 0) {
		printf("Invalid input! Using default iterations: 6\n");
		iter = 6;
	}
	if (iter > 50) {
		printf("Warning: High iteration count (%d) may be slow. Consider using 6-20.\n", iter);
	}

	q.x = (float)strtod(argc[2], NULL);
	q.y = (float)strtod(argc[3], NULL);
	q.z = (float)strtod(argc[4], NULL);
	q.w = (float)strtod(argc[5], NULL);
	
	// Validate quaternion parameters
	if (q.x < -2.0f || q.x > 2.0f || q.y < -2.0f || q.y > 2.0f || 
		q.z < -2.0f || q.z > 2.0f || q.w < -2.0f || q.w > 2.0f) {
		printf("Warning: Quaternion parameters are outside recommended range (-2.0 to 2.0)\n");
		printf("This may result in unexpected behavior or black screen.\n");
	}
	
	printf("Using quaternion: (%.3f, %.3f, %.3f, %.3f)\n", q.x, q.y, q.z, q.w);
	printf("Step size: %.3f, Iterations: %d\n", s_size, iter);
	
	data = init_data();

	data->fract->step_size = s_size;
	data->fract->julia->c = q;
	data->fract->julia->max_iter = iter;
	return data;
}

int 						main(int argv, char **argc)
{
	t_data 					*data;

	printf("DEBUG: Starting main function...\n");
	data = get_args(argv, argc);
	printf("DEBUG: Data initialized, UI pointer: %p\n", data->ui);
	
	// Check if we're in UI-only mode
	if (argv == 2 && !(strcmp(argc[1], "-ui")))
	{
		printf("Running in UI-only mode. Exiting after UI display.\n");
		clean_up(data);
		return 0;
	}
	
	calculate_point_cloud(data);
	gl_retrieve_tris(data);
	clean_calcs(data);

	run_graphics(data->gl, data->fract->p1, data->fract->p0, data);
	if (data->gl->export)
	{
		printf("\nEXPORTING----\n");
		export_obj(data);
		printf("DONE\n");
	}

	clean_up(data);
	return 0;
}
