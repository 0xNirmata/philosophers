#include "philosophers.h"

int	philosophers(char **av)
{
	t_prog	prog;

	parsing(&prog, av);
	init(&prog);
	dinner(&prog);
	clean(&prog);
	return (0);
}
