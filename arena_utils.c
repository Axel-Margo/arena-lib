#include "../minishell.h"

void reset_arena(t_arena *arena) 
{
    if (!arena)
		return ;
    ft_memset(arena->buffer, 0, arena->offset);
	printf("%ld bytes have been replaced to zeros.\n", arena->offset);
    arena->offset = 0;
}

void	free_arena(t_arena *arena)
{
	if (!arena)
		return ;
	if (arena->buffer)
		free(arena->buffer);
	free(arena);
}

void	*alloc_arena(t_arena *arena, size_t elem_size)
{
	void	*ptr;

	if (arena->offset + elem_size > arena->size)
		return (NULL);
	ptr = &arena->buffer[arena->offset];
	arena->offset += elem_size;
	return (ptr);
}

void	*zalloc_arena(t_arena *arena, size_t size)
{
	void	*ptr;
	
	size = realign_size(size);
	ptr = alloc_arena(arena, size);
	if (ptr)
		ptr = ft_memset(ptr, 0, size);
	return (ptr);
}

int main()
{
	t_arena *arena;
	char *str;

	// Normal behaviour
	printf("Normal behaviour\n----------------- \n");
	arena = create_arena(104);
	str = zalloc_arena(arena, 68);
	str = ft_memcpy(str, "Un chasseur sachant chasser sans son chien est un tres bon chasseur.", 68);
	printf("%s\np1:%p\n\n", str, str);
	char *str1 = zalloc_arena(arena, 16);
	str1 = ft_memcpy(str1, "Deuxieme str", 16);
	printf("%s\np3:%p\n\n", str1, str1);

	// Arena reset check
	printf("Arena reset check\n----------------- \n");
	reset_arena(arena);
	str = zalloc_arena(arena, 101);
	str = ft_memcpy(str, "L'arene a bien été reinitialisée si p1 et p2 ont la meme adresse.", 75);
	printf("%s\np2:%p\n\n", str, str);
	
	// Memory overlap check
	printf("Memory overlap check\n----------------- \n");
	arena = create_arena(400);
	str = zalloc_arena(arena, 10);
	str = ft_memcpy(str , "Cette chaine doit etre > a 8 caracteres et aussi > au str2 que je vais memcpy.", 86);
	printf("str 1: %s\n", str);
	char *str2 = zalloc_arena(arena, 30);
	str2 = ft_memcpy(str2 , " -overlap happens here- ", 24);
	printf("Overlaped str 1: %s\n\n", str);

	// Procs SIGSEGV so test them individually from each others.
	
	// Use after free
	printf("Use after free behaviour\n----------------- \n");
	arena = create_arena(104);
	str = zalloc_arena(arena, 101);
	str = ft_memcpy(str, "012345", 6);
	free_arena(arena);
	printf("%s\n\n", str);
	str = zalloc_arena(arena, 4);
	str = ft_memcpy(str, "0123", 5);

	// Capacity check
	printf("Capacity overload\n----------------- \n");
	arena = create_arena(88);
	str = zalloc_arena(arena, 101);
	str = ft_memcpy(str, "012345", 6);
	printf("%s\n\n", str);
	free_arena(arena);
}
