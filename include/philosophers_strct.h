#ifndef PHILOSOPHERS_STRCT_H
# define PHILOSOPHERS_STRCT_H

# include <pthread.h>

typedef pthread_mutex_t	t_mtx;

typedef struct s_philo
{
	pthread_t		thread;
	int				id;
	int				meals_eaten;
	size_t			last_meal;
	size_t			time_to_die;
	size_t			time_to_eat;
	size_t			time_to_sleep;
	size_t			start_time;
	int				num_of_philos;
	int				num_times_to_eat;
	int				*dead;
	t_mtx			*r_fork;
	t_mtx			*l_fork;
	t_mtx			*write_lock;
	t_mtx			*dead_lock;
	t_mtx			*meal_lock;
}					t_philo;

typedef struct s_program
{
	int				dead_flag;
	t_mtx			start_flag;
	t_mtx			dead_lock;
	t_mtx			meal_lock;
	t_mtx			write_lock;
	t_philo			*philos;
	t_mtx			*forks;
}					t_program;

#endif