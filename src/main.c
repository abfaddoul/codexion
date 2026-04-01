/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdfaddo <abdfaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/25 15:22:07 by abdfaddo          #+#    #+#             */
/*   Updated: 2026/03/25 15:22:09 by abdfaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include "parsing.h"
#include "init.h"
#include "cleanup.h"
#include "error.h"
#include "simulation.h"
#include "coder.h"
#include "monitor.h"
#include "safe_access.h"
#include "time_utils.h"

static void	join_coder_threads(t_simulation *sim)
{
	int	i;

	i = 0;
	while (i < sim->config.num_coders)
	{
		pthread_join(sim->coders[i].thread, NULL);
		i++;
	}
}

static int	start_coder_threads(t_simulation *sim)
{
	int	i;

	i = 0;
	while (i < sim->config.num_coders)
	{
		if (pthread_create(&sim->coders[i].thread, NULL,
				coder_routine, &sim->coders[i]) != 0)
		{
			set_stop(sim, 1);
			pthread_mutex_lock(&sim->scheduler.mutex);
			pthread_cond_broadcast(&sim->scheduler.cond);
			pthread_mutex_unlock(&sim->scheduler.mutex);
			while (--i >= 0)
				pthread_join(sim->coders[i].thread, NULL);
			return (0);
		}
		i++;
	}
	return (1);
}

static int	start_simulation(t_simulation *sim)
{
	sim->start_time = get_time_ms();
	if (!start_coder_threads(sim))
		return (0);
	if (pthread_create(&sim->monitor_thread, NULL,
			monitor_routine, sim) != 0)
	{
		set_stop(sim, 1);
		pthread_mutex_lock(&sim->scheduler.mutex);
		pthread_cond_broadcast(&sim->scheduler.cond);
		pthread_mutex_unlock(&sim->scheduler.mutex);
		join_coder_threads(sim);
		return (0);
	}
	return (1);
}

static void	join_simulation(t_simulation *sim)
{
	join_coder_threads(sim);
	pthread_join(sim->monitor_thread, NULL);
}

int	main(int argc, char **argv)
{
	t_simulation	sim;
	t_config		config;

	if (!parse_args(&config, argc, argv))
		return (print_error(NULL));
	if (!init_simulation(&sim, &config))
		return (print_error(NULL));
	if (!init_dongles(&sim) || !init_coders(&sim) || !init_scheduler(&sim))
	{
		cleanup_simulation(&sim);
		return (print_error(NULL));
	}
	if (!start_simulation(&sim))
	{
		cleanup_simulation(&sim);
		return (print_error(NULL));
	}
	join_simulation(&sim);
	cleanup_simulation(&sim);
	return (0);
}
