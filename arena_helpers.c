#include "../minishell.h"

size_t	realign_size(size_t size)
{
	size_t aligned_size;

	aligned_size = (size + 7) & ~7;
	return (aligned_size);
}
