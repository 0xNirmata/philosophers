#include "philosophers.h"

bool	has_died(t_philo *philo)
{
	long	elapsed;
	long	time_to_die;

	if (get_bool(&philo->mutex, &philo->full))
		return (false);
	elapsed = gettime(MILLISECOND) - get_long(&philo->mutex,
			&philo->last_meal_time);
	time_to_die = philo->prog->time_to_die / 1e3;
	if (elapsed > time_to_die)
		return (true);
	return (false);
}

void	*monitoring(void *data)
{
	int		i;
	t_prog	*prog;

	prog = (t_prog *)data;
	while (!threads_running(&prog->mutexes, &prog->num_threads_running,
			prog->philo_number))
		;
	while (!simulation_end(prog))
	{
		i = -1;
		while (++i < prog->philo_number && !simulation_end(prog))
		{
			if (has_died(prog->philos + i))
				(set_bool(&prog->mutexes, &prog->end_simulation, true),
					write_status(DIED, prog->philos + i));
		}
	}
	return (NULL);
}
