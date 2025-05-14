#include "philosophers.h"

// 1e3 -> 1000 && 6e4 -> 60000
void	parsing(t_prog *prog, char **av)
{
	prog->philo_number = ft_atol(av[1]);
	if (prog->philo_number < 0 || prog->philo_number > 200)
		exit_error(RED"Error"RESET": philo number must be between 0 and 200");
	prog->time_to_die = ft_atol(av[2]) * 1e3;
	prog->time_to_eat = ft_atol(av[3]) * 1e3;
	prog->time_to_sleep = ft_atol(av[4]) * 1e3;
	if (prog->time_to_die < 6e4 || prog->time_to_eat < 6e4
		|| prog->time_to_sleep < 6e4)
		exit_error(RED "Error" RESET ": time stamps must be greater than 60ms");
	if (av[5])
		prog->nbr_limit_meals = ft_atol(av[5]);
	else
		prog->nbr_limit_meals = -1;
}
/**
 *? 1e3 is there to transform those entries into microseconds (µs)
 ** 6e4 is there to check if wether or not the entries are below 60 ms,
 ** if they are we then stop there
 */