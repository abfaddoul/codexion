/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor_routine.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdfaddo <abdfaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/25 15:30:59 by abdfaddo          #+#    #+#             */
/*   Updated: 2026/03/25 15:31:01 by abdfaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "monitor.h"
#include "simulation.h"
#include "coder.h"
#include "logger.h"
#include "time_utils.h"
#include "safe_access.h"

static void	stop_simulation(t_simulation *sim)
{
	set_stop(sim, 1);
	pthread_mutex_lock(&sim->scheduler.mutex);
	pthread_cond_broadcast(&sim->scheduler.cond);
	pthread_mutex_unlock(&sim->scheduler.mutex);
}

static int	check_burnout(t_simulation *sim, t_coder *coder)
{
	long			now;
	long			last_start;
	t_coder_state	state;

	state = get_coder_state(coder);
	if (state == DONE || state == BURNED_OUT)
		return (0);
	last_start = get_last_compile_start(coder);
	if (last_start == 0)
		last_start = sim->start_time;
	now = get_time_ms();
	if ((now - last_start) >= sim->config.time_to_burnout)
	{
		set_coder_state(coder, BURNED_OUT);
		log_burnout(sim, coder);
		stop_simulation(sim);
		return (1);
	}
	return (0);
}

static int	check_all_finished(t_simulation *sim)
{
	if (get_finished_coders(sim) == sim->config.num_coders)
	{
		stop_simulation(sim);
		return (1);
	}
	return (0);
}

void	*monitor_routine(void *arg)
{
	t_simulation	*sim;
	int				i;

	sim = (t_simulation *)arg;
	while (!get_stop(sim))
	{
		if (check_all_finished(sim))
			return (NULL);
		i = 0;
		while (i < sim->config.num_coders)
		{
			if (check_burnout(sim, &sim->coders[i]))
				return (NULL);
			i++;
		}
		usleep(1000);
	}
	return (NULL);
}
