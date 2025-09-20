#include "morphosis.h"

float3 						**alloc_float3_arr(float3 **mem, uint2 *len)
{
	uint 					size;
	float3					*triangle_pool;

	size = len->x + len->y;
	if (!size)
		return NULL;
	if (!mem)
	{
		// Allocate array of pointers
		if (!(mem = (float3 **)malloc(sizeof(float3 *) * size)))
			return NULL;
		// Allocate contiguous memory pool for all triangles
		if (!(triangle_pool = (float3 *)malloc(size * 3 * sizeof(float3))))
		{
			free(mem);
			return NULL;
		}
		// Point each array element to its triangle in the pool
		for (uint c = 0; c < size; c++)
		{
			mem[c] = &triangle_pool[c * 3];
		}
	}
	else
	{
		// Reallocate array of pointers
		if (!(mem = (float3 **)realloc(mem, sizeof(float3 *) * size)))
			return NULL;
		// Allocate new contiguous memory pool for additional triangles
		if (!(triangle_pool = (float3 *)malloc((size - len->x) * 3 * sizeof(float3))))
		{
			// If allocation fails, we need to clean up the realloc'd mem
			free(mem);
			return NULL;
		}
		// Point new array elements to their triangles in the pool
		for (uint c = len->x; c < size; c++)
		{
			mem[c] = &triangle_pool[(c - len->x) * 3];
		}
	}
	return mem;
}

float3						**arr_float3_cat(float3 **f_from, float3 **f_to, uint2 *len)
{
	uint					from_c;
	uint 					to_c;
	uint 					res_c;

	res_c = len->x + len->y;
	from_c = 0;
	to_c = len->x;
	if (!(f_to = alloc_float3_arr(f_to, len)))
		return NULL;

	while (to_c < res_c)
	{
		f_to[to_c][0] = f_from[from_c][0];
		f_to[to_c][1] = f_from[from_c][1];
		f_to[to_c][2] = f_from[from_c][2];
		to_c++;
		from_c++;
	}
	len->x = res_c;

	if (f_from)
	{
		for (uint i = 0; i < len->y; i++)
			free(f_from[i]);
		free(f_from);
		f_from = NULL;
	}

	len->y = 0;
	f_from = NULL;
	return f_to;
}
