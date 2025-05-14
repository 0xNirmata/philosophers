#include "philosophers.h"

void	*smalloc(size_t bites)
{
	void	*ret;

	ret = malloc(bites);
	if (ret == NULL)
		exit_error("Mallor error");
	return (ret);
}

static void	handled_mtx_error(int status, t_opcode opcode)
{
	if (status == 0)
		return ;
	if (status == EINVAL && (opcode == LOCK || opcode == UNLOCK))
		exit_error(RED "Error" RESET
			": The values specified by mutex is invalid.");
	else if (status == EINVAL && opcode == INIT)
		exit_error(RED "Error" RESET
			": The value specified by attr is invalid.");
	else if (status == EDEADLK)
		exit_error(RED "Error" RESET
			": A deadlock would occur if the thread blocked \
			waiting for mutex.");
	else if (status == EPERM)
		exit_error(RED"Error"RESET
			": The current thread does not hold a lock on mutex.");
	else if (status == ENOMEM)
		exit_error(RED"Error"RESET
			": The procces cannot allocate enough memory to \
			create another mutex.");
	else if (status == EBUSY)
		exit_error(RED"Error"RESET
			": mutex is locked.");
}

void	smutex(t_mtx *mtx, t_opcode opcode)
{
	if (opcode == LOCK)
		handled_mtx_error(pthread_mutex_lock(mtx), opcode);
	else if (opcode == UNLOCK)
		handled_mtx_error(pthread_mutex_unlock(mtx), opcode);
	else if (opcode == INIT)
		handled_mtx_error(pthread_mutex_init(mtx, NULL), opcode);
	else if (opcode == DESTROY)
		handled_mtx_error(pthread_mutex_destroy(mtx), opcode);
	else
		exit_error(RED "Error" RESET ": wrong opcode for mutexes.");
}

static void	handle_thread_error(int status, t_opcode opcode)
{
	if (status == 0)
		return ;
	if (status == EAGAIN)
		exit_error(RED"Error"RESET
			": No ressources to create another thread.");
	else if (status == EPERM)
		exit_error(RED"Error"RESET
			": The caller does not have appropriate permission.");
	else if (status == EINVAL && opcode == CREATE)
		exit_error(RED"Error"RESET
			": The value specified by attr is invalid");
	else if (status == EINVAL && (opcode == JOIN || opcode == DETACH))
		exit_error(RED"Error"RESET
			": The value specified by thread is not joinable.");
	else if (status == ESRCH)
		exit_error(RED"Error"RESET
			": No thread could be found corresponding to that specified"
			" by the given thread ID, thread.");
	else if (status == EDEADLK)
		exit_error(RED"Error"RESET
			": A deadlock was detected or the value of thread specified"
			" the calling thread.");
}

void	sthread(pthread_t *thread, void *(*foo)(void *),
	void *data, t_opcode opcode)
{
	if (opcode == CREATE)
		handle_thread_error(pthread_create(thread, NULL, foo, data), opcode);
	else if (opcode == JOIN)
		handle_thread_error(pthread_join(*thread, NULL), opcode);
	else if (opcode == DETACH)
		handle_thread_error(pthread_detach(*thread), opcode);
	else
		exit_error(RED"Error"RESET": Wrong opcode for thread. "
			"(<CREATE> <JOIN> <DETACH>)");
}
