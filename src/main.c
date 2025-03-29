#include "philosophers.h"

int	main(int ac, char **av)
{
	int				ret;
	t_program		prog;
	t_philo			philos[200];
	t_mtx			forks[200];

	if (ac < 5 || ac > 6)
	{
		printf("%sUsages:%s\n%s %s", RED, RESET, av[0], USAGE);
		return (1);
	}
	ret = global_init(&prog, philos, forks, av);
	if (ret != 0)
	{
		print_error(ret);
		return (ret);
	}
	clean(&prog);
	return (0);
}
