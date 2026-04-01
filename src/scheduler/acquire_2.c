/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   acquire_2.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdfaddo <abdfaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/26 11:48:04 by abdfaddo          #+#    #+#             */
/*   Updated: 2026/03/26 11:48:05 by abdfaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "dongle.h"
#include "coder.h"
#include "logger.h"
#include "time_utils.h"
#include "simulation.h"

t_dongle	*get_left_dongle(t_coder *coder)
{
	return (&coder->sim->dongles[coder->id - 1]);
}

t_dongle	*get_right_dongle(t_coder *coder)
{
	return (&coder->sim->dongles[coder->id % coder->sim->config.num_coders]);
}

int	dongle_ready(t_dongle *dongle, t_simulation *sim)
{
	long	now;

	if (dongle->in_use)
		return (0);
	if (dongle->last_release_time == 0)
		return (1);
	now = get_time_ms();
	if ((now - dongle->last_release_time) < sim->config.dongle_cooldown)
		return (0);
	return (1);
}

static int	claim_both_dongles(t_coder *coder, t_dongle *left, t_dongle *right)
{
	pthread_mutex_lock(&left->mutex);
	if (!dongle_ready(left, coder->sim))
		return (pthread_mutex_unlock(&left->mutex), 0);
	left->in_use = 1;
	pthread_mutex_unlock(&left->mutex);
	pthread_mutex_lock(&right->mutex);
	if (!dongle_ready(right, coder->sim))
	{
		pthread_mutex_unlock(&right->mutex);
		pthread_mutex_lock(&left->mutex);
		left->in_use = 0;
		pthread_mutex_unlock(&left->mutex);
		return (0);
	}
	right->in_use = 1;
	pthread_mutex_unlock(&right->mutex);
	return (1);
}

int	try_claim_dongles(t_coder *coder)
{
	t_dongle	*left;
	t_dongle	*right;

	left = get_left_dongle(coder);
	right = get_right_dongle(coder);
	if (left == right)
		return (0);
	if (!claim_both_dongles(coder, left, right))
		return (0);
	log_event(coder->sim, coder, "has taken a dongle");
	log_event(coder->sim, coder, "has taken a dongle");
	return (1);
}
