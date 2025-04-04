#include "philosophers.h"

void	eating(t_philo *philo)
{
	pthread_mutex_lock(philo->r_fork);
	print_philo_action(philo, " has taken a fork.\n", get_philotime());
	pthread_mutex_unlock(philo->r_fork);
}

/*void	sleeping(void)
{
	
}

void	thinking(void)
{
	
}*/
