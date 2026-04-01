/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_scheduler.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdfaddo <abdfaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 18:06:03 by abdfaddo          #+#    #+#             */
/*   Updated: 2026/03/24 18:06:04 by abdfaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "init.h"
#include "scheduler.h"
#include "simulation.h"
#include "codexion.h"

static int	init_scheduler_sync(t_scheduler *scheduler)
{
	if (pthread_mutex_init(&scheduler->mutex, NULL) != 0)
		return (0);
	if (pthread_cond_init(&scheduler->cond, NULL) != 0)
	{
		pthread_mutex_destroy(&scheduler->mutex);
		return (0);
	}
	return (1);
}

int	init_scheduler(t_simulation *sim)
{
	t_scheduler	*scheduler;

	if (!sim)
		return (0);
	scheduler = &sim->scheduler;
	scheduler->policy = sim->config.scheduling_policy;
	scheduler->queue = NULL;
	scheduler->size = 0;
	scheduler->capacity = 0;
	scheduler->next_sequence = 0;
	if (!init_scheduler_sync(scheduler))
		return (0);
	return (1);
}
