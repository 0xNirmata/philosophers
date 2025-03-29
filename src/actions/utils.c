#include "philosophers.h"

size_t	get_philotime(void)
{
	static int		start_sec = 0;
	static int		start_usec = 0;
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	if (start_sec == 0 && start_usec == 0)
	{
		start_sec = tv.tv_sec;
		start_usec = tv.tv_usec;
	}
	return (((tv.tv_sec - start_sec) * 1000) + \
			((tv.tv_usec - start_usec) / 1000));
}
