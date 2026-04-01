/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   logger.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdfaddo <abdfaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 16:57:17 by abdfaddo          #+#    #+#             */
/*   Updated: 2026/03/24 17:05:30 by abdfaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "logger.h"
#include "simulation.h"
#include "time_utils.h"
#include "safe_access.h"
#include "coder.h"
#include "codexion.h"

void	log_event(t_simulation *sim, t_coder *coder, char *message)
{
	long	timestamp;

	pthread_mutex_lock(&sim->print_mutex);
	if (!get_stop(sim))
	{
		timestamp = elapsed_time(sim->start_time);
		printf("%ld %d %s\n", timestamp, coder->id, message);
	}
	pthread_mutex_unlock(&sim->print_mutex);
}

void	log_burnout(t_simulation *sim, t_coder *coder)
{
	long	timestamp;

	pthread_mutex_lock(&sim->print_mutex);
	timestamp = elapsed_time(sim->start_time);
	printf("%ld %d burned out\n", timestamp, coder->id);
	pthread_mutex_unlock(&sim->print_mutex);
}
