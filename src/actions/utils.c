#include "philosophers.h"

size_t	get_philotime(void)
{
	int				start_sec;
	int				start_usec;
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	start_sec = tv.tv_sec;
	start_usec = tv.tv_usec;
	printf("%d -> %d\n", start_sec, start_usec);
	return (((tv.tv_sec - start_sec) * 1000) + \
			((tv.tv_usec - start_usec) % 1000));
}
