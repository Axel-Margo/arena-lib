#include "../minishell.h"

t_arena *create_arena(size_t size)
{
	t_arena *arena;

	arena = malloc(sizeof(t_arena));
	if (!arena)
		return (NULL);
	size = (size + 7) & ~7;
	arena->size = size;
	arena->buffer = malloc(arena->size);
	if (!arena->buffer)
	{
		free(arena);
		return (NULL);
	}
	arena->offset = 0;
	return (arena);
}
