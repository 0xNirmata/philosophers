#include "philosophers.h"

void	*routine(void *s)
{
	t_philo	*tmp;

	tmp = (t_philo *)s;
	print_philo_action(tmp, " is eating.", get_philotime() - get_philotime());
	return (tmp);
}

int	init_threads(t_program *prog)
{
	int	i;

	i = 0;
	while (i < prog->philos[0].num_of_philos)
	{
		if (pthread_create(&prog->philos[i].thread, NULL, \
						&routine, (void *)&prog->philos[i]))
			return (5);
		pthread_join(prog->philos[i].thread, NULL);
		i++;
	}
	return (0);
}
