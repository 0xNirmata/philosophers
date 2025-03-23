#include "philosophers.h"

void	*routine(void *s)
{
	(void)s;
	printf("test");
	return (s);
}

int	init_threads(t_program *prog)
{
	int	i;

	i = 0;
	while (i < prog->philos[0].num_of_philos)
	{
		if (pthread_create(&prog->philos[i].thread, NULL, \
						&routine, NULL))
			return (5);
		i++;
	}
	printf("%d\n", i);
	return (0);
}
