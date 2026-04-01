/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   safe_access.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdfaddo <abdfaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 16:49:46 by abdfaddo          #+#    #+#             */
/*   Updated: 2026/03/24 16:49:48 by abdfaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "safe_access.h"
#include "codexion.h"

/* ================== STOP FLAG ================== */

int	get_stop(t_simulation *sim)
{
	int	value;

	pthread_mutex_lock(&sim->stop_mutex);
	value = sim->stop;
	pthread_mutex_unlock(&sim->stop_mutex);
	return (value);
}

void	set_stop(t_simulation *sim, int value)
{
	pthread_mutex_lock(&sim->stop_mutex);
	sim->stop = value;
	pthread_mutex_unlock(&sim->stop_mutex);
}

/* ============ FINISHED CODERS ================= */

int	get_finished_coders(t_simulation *sim)
{
	int	value;

	pthread_mutex_lock(&sim->finished_mutex);
	value = sim->finished_coders;
	pthread_mutex_unlock(&sim->finished_mutex);
	return (value);
}

void	increment_finished_coders(t_simulation *sim)
{
	pthread_mutex_lock(&sim->finished_mutex);
	sim->finished_coders++;
	pthread_mutex_unlock(&sim->finished_mutex);
}

/* ============== COMPILE COUNT =================== */
void	increment_compile_count(t_coder *coder)
{
	pthread_mutex_lock(&coder->state_mutex);
	coder->compile_count++;
	pthread_mutex_unlock(&coder->state_mutex);
}
