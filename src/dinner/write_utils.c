#include "philosophers.h"

/**
 * [time_ms] [philo_id] [action]
 */
void	write_status(t_status status, t_philo *philo)
{
	long	elapsed;

	elapsed = gettime(MILLISECOND) - philo->prog->start_time;
	if (philo->full)
		return ;
	smutex(&philo->prog->write_mutex, LOCK);
	if ((status == TAKE_FFORK || status == TAKE_SFORK)
		&& !simulation_end(philo->prog))
		printf(WHITE "%-6ld" RESET "%d has taken a fork\n", elapsed,
			philo->id);
	else if (status == EATING && !simulation_end(philo->prog))
		printf(WHITE "%-6ld" RESET CYAN "%d is eating\n"RESET,
			elapsed, philo->id);
	else if (status == SLEEPING && !simulation_end(philo->prog))
		printf(WHITE "%-6ld" RESET "%d is sleeping\n", elapsed, philo->id);
	else if (status == THINKING && !simulation_end(philo->prog))
		printf(WHITE "%-6ld" RESET "%d is thinking\n", elapsed, philo->id);
	else if (status == DIED)
		printf(WHITE "%-6ld" RESET "%d died\n", elapsed, philo->id);
	smutex(&philo->prog->write_mutex, UNLOCK);
}
