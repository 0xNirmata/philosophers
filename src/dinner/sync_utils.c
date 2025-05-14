#include "philosophers.h"

void	wait_all_threads(t_prog *prog)
{
	while (!get_bool(&prog->mutexes, &prog->threads_ready))
		;
}

bool	threads_running(t_mtx *mtx, long *threads, long nphilo)
{
	bool	ret;

	ret = false;
	smutex(mtx, LOCK);
	if (*threads == nphilo)
		ret = true;
	smutex(mtx, UNLOCK);
	return (ret);
}

void	increase_long(t_mtx *mtx, long *value)
{
	smutex(mtx, LOCK);
	(*value)++;
	smutex(mtx, UNLOCK);
}

void	desync_philos(t_philo *philo)
{
	if (philo->prog->philo_number % 2 == 0)
	{
		if (philo->id % 2 == 0)
			ft_usleep(3e4, philo->prog);
	}
	else
	{
		if (philo->id % 2 == 0)
			thinking(philo, true);
	}
}
