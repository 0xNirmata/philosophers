#include "philosophers.h"

static inline bool	is_digit(char c)
{
	return (c >= '0' && c <= '9');
}

static inline bool	is_space(char c)
{
	return ((c > 9 && c < 13) || c == 32);
}

static const char	*valid_input(const char *str)
{
	int			len;
	const char	*fnumber;

	len = 0;
	while (is_space(*str))
		++str;
	if (*str == '+')
		++str;
	else if (*str == '-')
		exit_error(RED "Error" RESET ": entries can't ne negative values.");
	if (!is_digit(*str))
		exit_error(RED "Error" RESET ": entries must be digits only");
	fnumber = str;
	while (is_digit(*str++))
		++len;
	if (len > 10)
		exit_error(RED "Error" RESET ": entries must be less than INT_MAX");
	return (fnumber);
}

long	ft_atol(const char *str)
{
	long	ret;

	ret = 0;
	str = valid_input(str);
	while (is_digit(*str))
		ret = (ret * 10) + (*str++ - 48);
	if (ret > INT_MAX)
		exit_error(RED "Error" RESET ": entries must be less than INT_MAX");
	return (ret);
}
