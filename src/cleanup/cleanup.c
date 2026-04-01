/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdfaddo <abdfaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/25 15:15:28 by abdfaddo          #+#    #+#             */
/*   Updated: 2026/03/25 15:15:34 by abdfaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cleanup.h"
#include "codexion.h"
#include "coder.h"
#include "dongle.h"

/* ================== DONGLES ================== */

static void	cleanup_dongles(t_simulation *sim)
{
	int	i;

	if (!sim->dongles)
		return ;
	i = 0;
	while (i < sim->config.num_coders)
	{
		pthread_mutex_destroy(&sim->dongles[i].mutex);
		i++;
	}
	free(sim->dongles);
	sim->dongles = NULL;
}

/* ================== CODERS ================== */

static void	cleanup_coders(t_simulation *sim)
{
	int	i;

	if (!sim->coders)
		return ;
	i = 0;
	while (i < sim->config.num_coders)
	{
		pthread_mutex_destroy(&sim->coders[i].state_mutex);
		i++;
	}
	free(sim->coders);
	sim->coders = NULL;
}

/* ================== SCHEDULER ================== */

static void	cleanup_scheduler(t_simulation *sim)
{
	pthread_mutex_destroy(&sim->scheduler.mutex);
	pthread_cond_destroy(&sim->scheduler.cond);
	if (sim->scheduler.queue)
		free(sim->scheduler.queue);
	sim->scheduler.queue = NULL;
}

/* ================== SIMULATION ================== */

void	cleanup_simulation(t_simulation *sim)
{
	if (!sim)
		return ;
	cleanup_dongles(sim);
	cleanup_coders(sim);
	cleanup_scheduler(sim);
	pthread_mutex_destroy(&sim->print_mutex);
	pthread_mutex_destroy(&sim->stop_mutex);
	pthread_mutex_destroy(&sim->finished_mutex);
}
