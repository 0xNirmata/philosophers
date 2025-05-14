#include "philosophers.h"

static void	set_forks(t_philo *philo, t_fork *forks, int ph_pos)
{
	int	philo_number;

	philo_number = philo->prog->philo_number;
	philo->first_fork = &forks[(ph_pos + 1) % philo_number];
	philo->second_fork = &forks[ph_pos];
	if ((philo->id % 2) == 0)
	{
		philo->first_fork = &forks[ph_pos];
		philo->second_fork = &forks[(ph_pos + 1) % philo_number];
	}
}

static void	philo_init(t_prog *prog)
{
	int		i;
	t_philo	*philo;

	i = -1;
	while (++i < prog->philo_number)
	{
		philo = prog->philos + i;
		philo->id = i + 1;
		philo->full = false;
		philo->last_meal_time = 0;
		philo->prog = prog;
		smutex(&philo->mutex, INIT);
		set_forks(philo, prog->forks, i);
	}
}

void	init(t_prog *prog)
{
	int		i;

	i = -1;
	prog->threads_ready = false;
	prog->end_simulation = false;
	prog->num_threads_running = 0;
	prog->philos = smalloc(prog->philo_number * sizeof(t_philo));
	smutex(&prog->mutexes, INIT);
	smutex(&prog->write_mutex, INIT);
	prog->forks = smalloc(prog->philo_number * sizeof(t_fork));
	while (++i < prog->philo_number)
		(smutex(&prog->forks[i].fork, INIT), prog->forks[i].id = i);
	philo_init(prog);
}

/**
 ** We then init everything, we have to wait every threads before
 ** starting the dinner, and we keepping in mind the number
 ** of threads running (to check if wether or not they are all terminated etc)
 ** we do not need if condition for malloc bc this smalloc function takes cares
 ** of it all (exiting in the function if malloc fails)
 */
