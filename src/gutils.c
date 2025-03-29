#include "philosophers.h"

void	print_philo_action(t_philo *philo, char *str, size_t time)
{
	printf("%lu : %d %s\n", time, philo->id, str);
	return ;
}

void	print_error(int cerror)
{
	char	*s;

	s = NULL;
	printf("%sError%s: ", RED, RESET);
	if (cerror == 1)
		s = NUM_ERROR;
	else if (cerror == 2)
		s = PHILO_ERROR;
	else if (cerror == 3)
		s = ENTRIES_ERROR;
	else if (cerror == 4)
		s = MTX_ERROR;
	else if (cerror == 5)
		s = THREAD_ERROR;
	printf("%s\n", s);
}

void	clean(t_program *prog)
{
	pthread_mutex_destroy(&prog->dead_lock);
	pthread_mutex_destroy(&prog->meal_lock);
	pthread_mutex_destroy(&prog->write_lock);
}
