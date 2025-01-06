#ifndef PHILOSOPHERS_H
# define PHILOSOPHERS_H

/* colors */
# define RED			"\033[0;31m"
# define WHITE			"\x1B[37m"
# define BLACK          "\033[0;30m"
# define GREEN          "\033[0;32m"
# define MAGENTA        "\033[0;35m"
# define CYAN           "\033[0;36m"
# define RESET          "\033[0m"

# include <stdio.h>
# include <sys/time.h>
# include <unistd.h>

/* Main logic */
int	philosophers(void);

#endif
