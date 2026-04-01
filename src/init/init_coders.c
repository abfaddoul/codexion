/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_coders.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdfaddo <abdfaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 17:58:41 by abdfaddo          #+#    #+#             */
/*   Updated: 2026/03/24 17:58:42 by abdfaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "init.h"
#include "simulation.h"
#include "coder.h"
#include "codexion.h"

static int	init_one_coder(t_coder *coder, t_simulation *sim, int index)
{
	coder->id = index + 1;
	coder->thread = 0;
	coder->compile_count = 0;
	coder->last_compile_start = 0;
	coder->state = WAITING;
	coder->sim = sim;
	if (pthread_mutex_init(&coder->state_mutex, NULL) != 0)
		return (0);
	return (1);
}

static void	destroy_initialized_coders(t_coder *coders, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		pthread_mutex_destroy(&coders[i].state_mutex);
		i++;
	}
}

int	init_coders(t_simulation *sim)
{
	int	i;

	if (!sim)
		return (0);
	sim->coders = malloc(sizeof(t_coder) * sim->config.num_coders);
	if (!sim->coders)
		return (0);
	i = 0;
	while (i < sim->config.num_coders)
	{
		if (!init_one_coder(&sim->coders[i], sim, i))
		{
			destroy_initialized_coders(sim->coders, i);
			free(sim->coders);
			sim->coders = NULL;
			return (0);
		}
		i++;
	}
	return (1);
}
