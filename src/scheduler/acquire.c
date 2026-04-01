/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   acquire.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdfaddo <abdfaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/26 11:15:53 by abdfaddo          #+#    #+#             */
/*   Updated: 2026/03/26 11:15:55 by abdfaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "dongle.h"
#include "coder.h"
#include "scheduler.h"
#include "safe_access.h"
#include "logger.h"

static void	handle_single_coder(t_coder *coder)
{
	t_dongle	*left;

	left = get_left_dongle(coder);
	pthread_mutex_lock(&left->mutex);
	if (dongle_ready(left, coder->sim))
	{
		left->in_use = 1;
		log_event(coder->sim, coder, "has taken a dongle");
	}
	pthread_mutex_unlock(&left->mutex);
	while (!get_stop(coder->sim))
		usleep(1000);
}

static int	start_acquire(t_coder *coder, t_scheduler *sched)
{
	t_request	req;

	req = create_request(coder);
	pthread_mutex_lock(&sched->mutex);
	if (!enqueue_request_locked(sched, req))
	{
		pthread_mutex_unlock(&sched->mutex);
		return (0);
	}
	pthread_cond_broadcast(&sched->cond);
	return (1);
}

static void	acquire_loop(t_coder *coder, t_scheduler *sched)
{
	t_request	dummy;

	while (!get_stop(coder->sim))
	{
		if (!wait_for_turn(coder, sched))
			break ;
		if (try_claim_dongles(coder))
		{
			queue_pop(sched, &dummy);
			pthread_mutex_unlock(&sched->mutex);
			return ;
		}
		wait_briefly(sched);
	}
	pthread_mutex_unlock(&sched->mutex);
}

void	acquire_dongles(t_coder *coder)
{
	t_scheduler	*sched;

	sched = &coder->sim->scheduler;
	if (coder->sim->config.num_coders == 1)
		return (handle_single_coder(coder));
	if (!start_acquire(coder, sched))
		return ;
	acquire_loop(coder, sched);
}
