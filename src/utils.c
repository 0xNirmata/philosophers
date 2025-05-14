#include "philosophers.h"

long	gettime(t_tcode tcode)
{
	struct timeval	tv;

	if (gettimeofday(&tv, NULL))
		exit_error(RED "Error" RESET ": Gettimeofday failed.");
	if (tcode == SECOND)
		return (tv.tv_sec + (tv.tv_usec / 1e6));
	else if (tcode == MILLISECOND)
		return ((tv.tv_sec * 1e3) + (tv.tv_usec / 1e3));
	else if (tcode == MICROSECOND)
		return ((tv.tv_sec * 1e6) + tv.tv_usec);
	else
		exit_error(RED "Error" RESET ": Wrong Time code.");
	return (1970);
}

void	clean(t_prog *prog)
{
	t_philo	*philos;
	int		i;

	i = -1;
	while (++i < prog->philo_number)
	{
		philos = prog->philos + i;
		smutex(&philos->mutex, DESTROY);
	}
	smutex(&prog->write_mutex, DESTROY);
	smutex(&prog->mutexes, DESTROY);
	free(prog->philos);
	free(prog->forks);
}

void	exit_error(char *error)
{
	printf("%s\n", error);
	exit(EXIT_FAILURE);
}
