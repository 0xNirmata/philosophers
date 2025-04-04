#include "philosophers.h"

static int	check_entries(char **entries)
{
	int	i;
	int	j;

	i = 0;
	while (entries[++i])
	{
		j = -1;
		while (entries[i][++j])
			if (entries[i][j] < '0' || entries[i][j] > '9')
				return (1);
	}
	if (ft_atoi(entries[1]) > 200 || ft_atoi(entries[1]) < 1)
		return (2);
	i = 1;
	while (entries[++i])
	{
		if (ft_atoi(entries[i]) < 1)
			return (3);
	}
	return (0);
}

static void	init_main_args(t_philo *philos, char **entries, int i, int nphilo)
{
	philos[i].time_to_die = ft_atoi(entries[2]);
	philos[i].time_to_eat = ft_atoi(entries[3]);
	philos[i].time_to_sleep = ft_atoi(entries[4]);
	philos[i].num_of_philos = nphilo;
	if (entries[5])
		philos[i].num_times_to_eat = ft_atoi(entries[5]);
	else
		philos[i].num_times_to_eat = -1;
}

static void	init_philos(t_program *prog, t_philo *philos, char **entries)
{
	int	i;
	int	nphilo;

	i = -1;
	nphilo = ft_atoi(entries[1]);
	while (++i < nphilo)
	{
		philos[i].id = i;
		philos[i].meals_eaten = 0;
		philos[i].last_meal = 0;
		init_main_args(philos, entries, i, nphilo);
		philos[i].start_time = get_philotime();
		philos[i].dead = &prog->dead_flag;
		philos[i].write_lock = &prog->write_lock;
		philos[i].dead_lock = &prog->dead_lock;
		philos[i].meal_lock = &prog->meal_lock;
	}
}

static int	init_prog(t_program *prog, t_philo *philos)
{
	prog->dead_flag = 0;
	if (pthread_mutex_init(&prog->start_flag, NULL))
		return (4);
	if (pthread_mutex_init(&prog->dead_lock, NULL))
		return (4);
	if (pthread_mutex_init(&prog->meal_lock, NULL))
		return (4);
	if (pthread_mutex_init(&prog->write_lock, NULL))
		return (4);
	prog->philos = philos;
	pthread_mutex_lock(&prog->start_flag);
	return (0);
}



int	global_init(t_program *prog, t_philo *philos, \
	pthread_mutex_t *forks, char **entries)
{
	int	ret;
	int	i;

	i = -1;
	ret = check_entries(entries);
	if (ret != 0)
		return (ret);
	ret = init_prog(prog, philos);
	if (ret != 0)
		return (ret);
	init_philos(prog, philos, entries);
	while (++i < philos[0].num_of_philos)
	{
		pthread_mutex_init(&forks[i], NULL);
	}
	prog->forks = forks;
	ret = init_threads(prog);
	if (ret != 0)
		return (ret);
	assign_forks(philos, forks);
	return (0);
}
