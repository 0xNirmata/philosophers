#include "philosophers.h"

int	main(int ac, char **av)
{
	if (ac < 5 || ac > 6)
	{
		printf("%sUsages:%s\n%s <philo_number> <time_to_die> \
<time_to_eat> <time_to_sleep> \
[time_each_philo_must_eat]\n", RED, RESET, av[0]);
		return (1);
	}
	printf(CYAN"\n\
██████╗ ██╗  ██╗██╗██╗      ██████╗ ███████╗ ██████╗ ██████╗ ██╗  ██╗███████╗██████╗ ███████╗\n\
██╔══██╗██║  ██║██║██║     ██╔═══██╗██╔════╝██╔═══██╗██╔══██╗██║  ██║██╔════╝██╔══██╗██╔════╝\n\
██████╔╝███████║██║██║     ██║   ██║███████╗██║   ██║██████╔╝███████║█████╗  ██████╔╝███████╗\n\
██╔═══╝ ██╔══██║██║██║     ██║   ██║╚════██║██║   ██║██╔═══╝ ██╔══██║██╔══╝  ██╔══██╗╚════██║\n\
██║     ██║  ██║██║███████╗╚██████╔╝███████║╚██████╔╝██║     ██║  ██║███████╗██║  ██║███████║\n\
╚═╝     ╚═╝  ╚═╝╚═╝╚══════╝ ╚═════╝ ╚══════╝ ╚═════╝ ╚═╝     ╚═╝  ╚═╝╚══════╝╚═╝  ╚═╝╚══════╝\n\
\n"RESET);
	return (philosophers(av));
}

/* 
	int				start_sec, start_usec;
	struct timeval	tv;

	(void)av;
	(void)ac;
	gettimeofday(&tv, NULL);
	start_sec = tv.tv_sec;
	start_usec = tv.tv_usec;
*/
	
// ((tv.tv_sec - start_sec) * 1000) + ((tv.tv_usec - start_usec) % 1000) -> time in milisecondes