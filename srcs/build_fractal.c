#include "morphosis.h"
#include <pthread.h>
#include <unistd.h>

// Structure for thread data
typedef struct {
	t_data *data;
	size_t start_z;
	size_t end_z;
} thread_data_t;

// Thread function for Julia set computation
void *compute_julia_thread(void *arg) {
	thread_data_t *tdata = (thread_data_t *)arg;
	t_fract *f = tdata->data->fract;
	
	for (size_t z = tdata->start_z; z < tdata->end_z; z++) {
		for (size_t y = 0; y < f->grid_size; y++) {
			for (size_t x = 0; x < f->grid_size; x++) {
				for (int c = 0; c < 8; c++) {
					size_t idx = (z * f->grid_size * f->grid_size + y * f->grid_size + x) * 8 + c;
					tdata->data->vertexpos[idx].x = f->grid.x[x] + f->voxel[c].dx;
					tdata->data->vertexpos[idx].y = f->grid.y[y] + f->voxel[c].dy;
					tdata->data->vertexpos[idx].z = f->grid.z[z] + f->voxel[c].dz;
					tdata->data->vertexval[idx] = sample_4D_Julia(f->julia, tdata->data->vertexpos[idx]);
				}
			}
		}
	}
	return NULL;
}

void						build_fractal(t_data *data)
{
	t_fract 				*f;
	float3 					**new_tris;
	size_t 					i;
	uint2					pos;
	int						num_threads;
	pthread_t				*threads;
	thread_data_t			*thread_data;

	i = 0;
	f = data->fract;
	data->len.x = 0;
	data->len.y = 0;
	pos.x = 0;
	pos.y = 0;
	new_tris = NULL;
	
	// Get number of CPU cores
	num_threads = (int)sysconf(_SC_NPROCESSORS_ONLN);
	if (num_threads < 1) num_threads = 1;
	if (num_threads > 8) num_threads = 8; // Limit to 8 threads for stability
	
	printf("Computing Julia set values with %d threads...\n", num_threads);
	
	// Allocate thread data
	threads = malloc(num_threads * sizeof(pthread_t));
	thread_data = malloc(num_threads * sizeof(thread_data_t));
	
	if (!threads || !thread_data) {
		error(MALLOC_FAIL_ERR, data);
	}
	
	// Create threads
	for (int t = 0; t < num_threads; t++) {
		thread_data[t].data = data;
		thread_data[t].start_z = (f->grid_size * t) / num_threads;
		thread_data[t].end_z = (f->grid_size * (t + 1)) / num_threads;
		
		if (pthread_create(&threads[t], NULL, compute_julia_thread, &thread_data[t]) != 0) {
			error(MALLOC_FAIL_ERR, data);
		}
	}
	
	// Wait for all threads to complete
	for (int t = 0; t < num_threads; t++) {
		pthread_join(threads[t], NULL);
	}
	
	// Clean up thread data
	free(threads);
	free(thread_data);
	
	// Phase 2: Sequential marching cubes (not easily parallelizable due to data dependencies)
	printf("Generating triangles with marching cubes...\n");
	for (size_t z = 0; z < f->grid_size; z++)
	{
        for (size_t y = 0; y < f->grid_size; y++)
		{
            for (size_t x = 0; x < f->grid_size; x++)
			{
				pos.y += 8;
				new_tris = polygonise(data->vertexpos, data->vertexval, &pos, data);
				if (new_tris)
				{
					if (!(data->triangles = arr_float3_cat(new_tris, data->triangles, &data->len)))
						error(MALLOC_FAIL_ERR, data);
				}
				pos.x = pos.y;
			}
		}
	}
	data->gl->num_tris = data->len.x;
	data->gl->num_pts = data->len.x * 3 * 3;
}
