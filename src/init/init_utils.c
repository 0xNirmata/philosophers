#include "philosophers.h"

void	*routine(void *s)
{
	t_program	*tmp;

	tmp = (t_program *)s;
	eating(&tmp->philos[0]);
	return (tmp);
}

int	init_threads(t_program *prog)
{
	int	i;

	i = 0;
	while (i < prog->philos[0].num_of_philos)
	{
		if (pthread_create(&prog->philos[i].thread, NULL, \
						&routine, (void *)&prog))
			return (5);
		pthread_join(prog->philos[i].thread, NULL);
		i++;
	}
	return (0);
}

void	assign_forks(t_philo *philos, t_mtx *forks)
{
	int	i;

	i = 0;
	while (i < philos->num_of_philos)
	{
		if (i % 2 == 0)
			philos->r_fork = &forks[i];
	}
}
