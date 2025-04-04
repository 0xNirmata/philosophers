#ifndef PHILOSOPHERS_H
# define PHILOSOPHERS_H

/* colors */
# define RED			"\033[0;31m"
# define WHITE			"\x1B[37m"
# define BLACK          "\033[0;30m"
# define GREEN          "\033[0;32m"
# define MAGENTA        "\033[0;35m"
# define CYAN           "\033[0;36m"
# define RESET          "\033[0m"

# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>
# include <sys/time.h>

# include "philosophers_strct.h"

# define MTX_ERROR		"mutex init as failed"
# define THREAD_ERROR	"thread init as failed"
# define ENTRIES_ERROR	"entries must be greater than 0"
# define NUM_ERROR		"only numbers are accepted as input."
# define PHILO_ERROR	"number of philos must be contained between 1 and 200"
# define USAGE			"<philo_number> <time_to_die> <time_to_eat> \
<time_to_sleep> [time_each_philo_must_eat]\n"

/* Init */
int		init_threads(t_program *prog);
void	assign_forks(t_philo *philos, t_mtx *forks);
int		global_init(t_program *prog, t_philo *tab, \
	pthread_mutex_t *forks, char **entries);

/* Actions */
size_t	get_philotime(void);
void	eating(t_philo *philo);

/* Utils */
void	clean(t_program *prog);
void	print_error(int cerror);
int		ft_atoi(const char *nptr);
void	print_philo_action(t_philo *philo, char *str, size_t time);

#endif
