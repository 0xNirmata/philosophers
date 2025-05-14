#ifndef PHILOSOPHERS_H
# define PHILOSOPHERS_H

/* #include "libft.h" */
/* #include "mlx.h" */

# include <errno.h>
# include <limits.h>
# include <pthread.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>

/* COLOR */
# define RED "\033[0;31m"
# define WHITE "\x1B[37m"
# define BLACK "\033[0;30m"
# define GREEN "\033[0;32m"
# define MAGENTA "\033[0;35m"
# define CYAN "\033[0;36m"
# define RESET "\033[0m"

// OPCODE for mutexes and threads
typedef enum e_opcode
{
	LOCK,
	UNLOCK,
	INIT,
	DESTROY,
	CREATE,
	JOIN,
	DETACH,
}						t_opcode;

typedef enum e_tcode
{
	SECOND,
	MILLISECOND,
	MICROSECOND,
}						t_tcode;

typedef enum e_status
{
	EATING,
	SLEEPING,
	THINKING,
	TAKE_FFORK,
	TAKE_SFORK,
	DIED,
}						t_status;

typedef pthread_mutex_t	t_mtx;
typedef struct s_prog	t_prog;

/* STRUCTS */
typedef struct s_fork
{
	int					id;
	t_mtx				fork;
}						t_fork;

typedef struct s_philo
{
	int					id;
	long				meals_counter;
	bool				full;
	long				last_meal_time;
	t_fork				*first_fork;
	t_fork				*second_fork;
	pthread_t			thread_id;
	t_mtx				mutex;
	t_prog				*prog;
}						t_philo;

struct					s_prog
{
	long				philo_number;
	long				time_to_die;
	long				time_to_eat;
	long				time_to_sleep;
	long				nbr_limit_meals;
	long				start_time;
	bool				threads_ready;
	bool				end_simulation;
	long				num_threads_running;
	pthread_t			monitor;
	t_mtx				write_mutex;
	t_mtx				mutexes;
	t_fork				*forks;
	t_philo				*philos;
};

/************** PHILOSOPHERS **************/
int						philosophers(char **av);
void					exit_error(char *error);

/* PARSING */
void					parsing(t_prog *prog, char **av);

/* INIT */
void					init(t_prog *prog);
void					*smalloc(size_t bites);
//* Ensure that mutexes creation worked correctly (safe mutex)
void					smutex(t_mtx *mtx, t_opcode opcode);
//* Ensure that thread creation worked correctly (safe thread)
void					sthread(pthread_t *thread, void *(*foo)(void *),
							void *data, t_opcode opcode);

/* DINNER */
void					dinner(t_prog *prog);
long					gettime(t_tcode tcode);
void					*monitoring(void *data);
bool					has_died(t_philo *philo);
void					desync_philos(t_philo *philo);
void					wait_all_threads(t_prog *prog);
void					increase_long(t_mtx *mtx, long *value);
void					thinking(t_philo *philo, bool before_sim);
bool					threads_running(t_mtx *mtx, long *threads, long nphilo);

/* GETTER SETTER */
long					get_long(t_mtx *mtx, long *value);
bool					get_bool(t_mtx *mtx, bool *value);
void					set_long(t_mtx *mtx, long *dest, long value);
void					set_bool(t_mtx *mtx, bool *dest, bool value);
bool					simulation_end(t_prog *prog);

/* WRITE */
void					write_status(t_status status, t_philo *philo);

/* CLEAN */
void					clean(t_prog *prog);

/* FT */
long					ft_atol(const char *str);
void					ft_usleep(long usec, t_prog *prog);

#endif
