/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_simulation.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdfaddo <abdfaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 17:27:03 by abdfaddo          #+#    #+#             */
/*   Updated: 2026/03/24 17:27:07 by abdfaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "init.h"
#include "simulation.h"
#include "error.h"
#include "codexion.h"

static int	init_simulation_mutexes(t_simulation *sim)
{
	if (pthread_mutex_init(&sim->print_mutex, NULL) != 0)
		return (0);
	if (pthread_mutex_init(&sim->stop_mutex, NULL) != 0)
	{
		pthread_mutex_destroy(&sim->print_mutex);
		return (0);
	}
	if (pthread_mutex_init(&sim->finished_mutex, NULL) != 0)
	{
		pthread_mutex_destroy(&sim->print_mutex);
		pthread_mutex_destroy(&sim->stop_mutex);
		return (0);
	}
	return (1);
}

int	init_simulation(t_simulation *sim, t_config *config)
{
	if (!sim || !config)
		return (print_error("init_simulation: invalid input"));
	memset(sim, 0, sizeof(t_simulation));
	sim->config = *config;
	sim->start_time = 0;
	sim->stop = 0;
	sim->finished_coders = 0;
	sim->coders = NULL;
	sim->dongles = NULL;
	sim->scheduler.queue = NULL;
	if (!init_simulation_mutexes(sim))
		return (print_error("mutex init failed"));
	return (1);
}
