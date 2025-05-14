#include "philosophers.h"

void	ft_usleep(long usec, t_prog *prog)
{
	long	rem;
	long	start;
	long	elapsed;

	start = gettime(MICROSECOND);
	while ((gettime(MICROSECOND) - start) < usec)
	{
		if (simulation_end(prog))
			break ;
		elapsed = gettime(MICROSECOND) - start;
		rem = usec - elapsed;
		if (rem > 1e3)
			usleep(rem / 2);
		else
		{
			while ((gettime(MICROSECOND) - start) < usec)
				;
		}
	}
}
