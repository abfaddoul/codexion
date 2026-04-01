/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cooldown.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdfaddo <abdfaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/25 16:34:33 by abdfaddo          #+#    #+#             */
/*   Updated: 2026/03/25 16:34:35 by abdfaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "dongle.h"
#include "simulation.h"
#include "time_utils.h"
#include "codexion.h"

int	dongle_is_available(t_dongle *dongle, t_simulation *sim)
{
	long	now;

	if (!dongle || !sim)
		return (0);
	pthread_mutex_lock(&dongle->mutex);
	if (dongle->in_use)
	{
		pthread_mutex_unlock(&dongle->mutex);
		return (0);
	}
	if (dongle->last_release_time == 0)
	{
		pthread_mutex_unlock(&dongle->mutex);
		return (1);
	}
	now = get_time_ms();
	if ((now - dongle->last_release_time) < sim->config.dongle_cooldown)
	{
		pthread_mutex_unlock(&dongle->mutex);
		return (0);
	}
	pthread_mutex_unlock(&dongle->mutex);
	return (1);
}
