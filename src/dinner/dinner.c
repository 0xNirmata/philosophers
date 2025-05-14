#include "philosophers.h"

void	thinking(t_philo *philo, bool before_sim)
{
	long	time_eat;
	long	time_sleep;
	long	time_think;

	if (!before_sim)
		write_status(THINKING, philo);
	if (philo->prog->philo_number % 2 == 0)
		return ;
	time_eat = philo->prog->time_to_eat;
	time_sleep = philo->prog->time_to_sleep;
	time_think = time_eat * 2 - time_sleep;
	if (time_think < 0)
		time_think = 0;
	ft_usleep(time_think * 0.42, philo->prog);
}

void	*lonely_philo(void *data)
{
	t_philo	*philo;

	philo = (t_philo *)data;
	wait_all_threads(philo->prog);
	set_long(&philo->mutex, &philo->last_meal_time, gettime(MILLISECOND));
	increase_long(&philo->prog->mutexes, &philo->prog->num_threads_running);
	write_status(TAKE_FFORK, philo);
	while (!simulation_end(philo->prog))
		usleep(200);
	return (NULL);
}

static void	eat(t_philo *philo)
{
	smutex(&philo->first_fork->fork, LOCK);
	write_status(TAKE_FFORK, philo);
	smutex(&philo->second_fork->fork, LOCK);
	write_status(TAKE_SFORK, philo);
	set_long(&philo->mutex, &philo->last_meal_time, gettime(MILLISECOND));
	philo->meals_counter++;
	write_status(EATING, philo);
	ft_usleep(philo->prog->time_to_eat, philo->prog);
	if (philo->prog->nbr_limit_meals > 0
		&& philo->meals_counter == philo->prog->nbr_limit_meals)
		set_bool(&philo->mutex, &philo->full, true);
	smutex(&philo->first_fork->fork, UNLOCK);
	smutex(&philo->second_fork->fork, UNLOCK);
}

void	*dinner_simulation(void *data)
{
	t_philo	*philo;

	philo = (t_philo *)data;
	wait_all_threads(philo->prog);
	set_long(&philo->mutex, &philo->last_meal_time, gettime(MILLISECOND));
	increase_long(&philo->prog->mutexes, &philo->prog->num_threads_running);
	desync_philos(philo);
	while (!simulation_end(philo->prog))
	{
		if (philo->full)
			break ;
		eat(philo);
		write_status(SLEEPING, philo);
		ft_usleep(philo->prog->time_to_sleep, philo->prog);
		thinking(philo, false);
	}
	return (NULL);
}

void	dinner(t_prog *prog)
{
	int	i;

	i = -1;
	if (prog->nbr_limit_meals == 0)
		return ;
	else if (prog->philo_number == 1)
		sthread(&prog->philos[0].thread_id, lonely_philo, &prog->philos[0],
			CREATE);
	else
	{
		while (++i < prog->philo_number)
			sthread(&prog->philos[i].thread_id, dinner_simulation,
				&prog->philos[i], CREATE);
	}
	sthread(&prog->monitor, monitoring, prog, CREATE);
	prog->start_time = gettime(MILLISECOND);
	set_bool(&prog->mutexes, &prog->threads_ready, true);
	i = -1;
	while (++i < prog->philo_number)
		sthread(&prog->philos[i].thread_id, NULL, NULL, JOIN);
	set_bool(&prog->mutexes, &prog->end_simulation, true);
	sthread(&prog->monitor, NULL, NULL, JOIN);
}
