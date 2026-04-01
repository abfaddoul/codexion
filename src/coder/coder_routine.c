/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_routine.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdfaddo <abdfaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/25 15:52:38 by abdfaddo          #+#    #+#             */
/*   Updated: 2026/03/25 15:55:00 by abdfaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "coder.h"
#include "safe_access.h"
#include "dongle.h"
#include "scheduler.h"
#include "time_utils.h"

static int	coder_is_done(t_coder *coder)
{
	if (get_compile_count(coder) >= coder->sim->config.required_compiles)
	{
		update_coder_state(coder, DONE, NULL);
		increment_finished_coders(coder->sim);
		return (1);
	}
	return (0);
}

static void	wake_waiting_coders(t_coder *coder)
{
	pthread_mutex_lock(&coder->sim->scheduler.mutex);
	pthread_cond_broadcast(&coder->sim->scheduler.cond);
	pthread_mutex_unlock(&coder->sim->scheduler.mutex);
}

static int	coder_should_burnout(t_coder *coder)
{
	long	now;
	long	last_start;

	last_start = get_last_compile_start(coder);
	if (last_start == 0)
		last_start = coder->sim->start_time;
	now = get_time_ms();
	if ((now - last_start) >= coder->sim->config.time_to_burnout)
		return (1);
	return (0);
}

static int	handle_acquire_phase(t_coder *coder,
				t_dongle *left, t_dongle *right)
{
	update_coder_state(coder, ACQUIRING, NULL);
	acquire_dongles(coder);
	if (get_stop(coder->sim))
		return (0);
	if (coder_should_burnout(coder))
	{
		release_both_dongles(left, right);
		wake_waiting_coders(coder);
		return (0);
	}
	return (1);
}

void	*coder_routine(void *arg)
{
	t_coder		*coder;
	t_dongle	*left;
	t_dongle	*right;

	coder = (t_coder *)arg;
	left = get_left_dongle(coder);
	right = get_right_dongle(coder);
	while (!get_stop(coder->sim))
	{
		if (coder_is_done(coder))
			return (NULL);
		if (!handle_acquire_phase(coder, left, right))
			return (NULL);
		coder_compile(coder);
		release_both_dongles(left, right);
		wake_waiting_coders(coder);
		if (get_stop(coder->sim))
			return (NULL);
		coder_debug(coder);
		if (get_stop(coder->sim))
			return (NULL);
		coder_refactor(coder);
	}
	return (NULL);
}
