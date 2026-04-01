/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdfaddo <abdfaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 16:22:52 by abdfaddo          #+#    #+#             */
/*   Updated: 2026/03/24 16:22:54 by abdfaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "time_utils.h"
#include "codexion.h"

long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

long	elapsed_time(long start_time)
{
	return (get_time_ms() - start_time);
}

void	precise_sleep(long duration_ms)
{
	long	start;

	start = get_time_ms();
	while (elapsed_time(start) < duration_ms)
		usleep(500);
}
