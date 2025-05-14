#include "philosophers.h"

void	set_bool(t_mtx *mtx, bool *dest, bool value)
{
	smutex(mtx, LOCK);
	*dest = value;
	smutex(mtx, UNLOCK);
}

bool	get_bool(t_mtx *mtx, bool *value)
{
	bool	ret;

	smutex(mtx, LOCK);
	ret = *value;
	smutex(mtx, UNLOCK);
	return (ret);
}

void	set_long(t_mtx *mtx, long *dest, long value)
{
	smutex(mtx, LOCK);
	*dest = value;
	smutex(mtx, UNLOCK);
}

long	get_long(t_mtx *mtx, long *value)
{
	long	ret;

	smutex(mtx, LOCK);
	ret = *value;
	smutex(mtx, UNLOCK);
	return (ret);
}

bool	simulation_end(t_prog *prog)
{
	return (get_bool(&prog->mutexes, &prog->end_simulation));
}
