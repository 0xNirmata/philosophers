#include "philosophers.h"

int	main(int argc, char **argv)
{
	if (argc == 5 || argc == 6)
	{
		philosophers(argv);
	}
	else
		exit_error(RED "Usage" RESET ": ./philosophers 3 800 200 200 [5]");
	return (0);
}
