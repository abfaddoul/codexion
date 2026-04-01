/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_args.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdfaddo <abdfaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 15:55:42 by abdfaddo          #+#    #+#             */
/*   Updated: 2026/03/24 15:55:44 by abdfaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"
#include "codexion.h"

static int	is_number_in_range(const char *str, int allow_zero)
{
	long	value;
	int		i;

	if (!str || !str[0])
		return (0);
	i = 0;
	value = 0;
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		value = value * 10 + (str[i] - '0');
		if (value > 2147483647)
			return (0);
		i++;
	}
	if (allow_zero && value < 0)
		return (0);
	if (!allow_zero && value <= 0)
		return (0);
	return (1);
}

int	parse_scheduler_policy(const char *arg, t_sched_policy *policy)
{
	if (!arg || !policy)
		return (0);
	if (strcmp(arg, "fifo") == 0)
		*policy = FIFO;
	else if (strcmp(arg, "edf") == 0)
		*policy = EDF;
	else
		return (0);
	return (1);
}

int	validate_args(int argc, char **argv)
{
	t_sched_policy	policy;

	if (argc != 9)
		return (0);
	if (!is_number_in_range(argv[1], 0))
		return (0);
	if (!is_number_in_range(argv[2], 0))
		return (0);
	if (!is_number_in_range(argv[3], 0))
		return (0);
	if (!is_number_in_range(argv[4], 0))
		return (0);
	if (!is_number_in_range(argv[5], 0))
		return (0);
	if (!is_number_in_range(argv[6], 0))
		return (0);
	if (!is_number_in_range(argv[7], 1))
		return (0);
	if (!parse_scheduler_policy(argv[8], &policy))
		return (0);
	return (1);
}
