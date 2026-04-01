/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_dongles.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdfaddo <abdfaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 17:40:15 by abdfaddo          #+#    #+#             */
/*   Updated: 2026/03/24 17:40:18 by abdfaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "init.h"
#include "simulation.h"
#include "dongle.h"
#include "codexion.h"

static int	init_one_dongle(t_dongle *dongle, int id)
{
	dongle->id = id;
	dongle->in_use = 0;
	dongle->last_release_time = 0;
	if (pthread_mutex_init(&dongle->mutex, NULL) != 0)
		return (0);
	return (1);
}

static void	destroy_initialized_dongles(t_dongle *dongles, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		pthread_mutex_destroy(&dongles[i].mutex);
		i++;
	}
}

int	init_dongles(t_simulation *sim)
{
	int	i;

	if (!sim)
		return (0);
	sim->dongles = malloc(sizeof(t_dongle) * sim->config.num_coders);
	if (!sim->dongles)
		return (0);
	i = 0;
	while (i < sim->config.num_coders)
	{
		if (!init_one_dongle(&sim->dongles[i], i))
		{
			destroy_initialized_dongles(sim->dongles, i);
			free(sim->dongles);
			sim->dongles = NULL;
			return (0);
		}
		i++;
	}
	return (1);
}
