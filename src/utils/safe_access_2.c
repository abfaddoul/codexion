/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   safe_access_2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdfaddo <abdfaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 17:00:36 by abdfaddo          #+#    #+#             */
/*   Updated: 2026/03/24 17:00:37 by abdfaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "safe_access.h"
#include "codexion.h"

/* ============== CODER STATE =================== */

long	get_last_compile_start(t_coder *coder)
{
	long	value;

	pthread_mutex_lock(&coder->state_mutex);
	value = coder->last_compile_start;
	pthread_mutex_unlock(&coder->state_mutex);
	return (value);
}

void	set_last_compile_start(t_coder *coder, long value)
{
	pthread_mutex_lock(&coder->state_mutex);
	coder->last_compile_start = value;
	pthread_mutex_unlock(&coder->state_mutex);
}

t_coder_state	get_coder_state(t_coder *coder)
{
	t_coder_state	state;

	pthread_mutex_lock(&coder->state_mutex);
	state = coder->state;
	pthread_mutex_unlock(&coder->state_mutex);
	return (state);
}

void	set_coder_state(t_coder *coder, t_coder_state state)
{
	pthread_mutex_lock(&coder->state_mutex);
	coder->state = state;
	pthread_mutex_unlock(&coder->state_mutex);
}

/* ============== COMPILE COUNT =================== */

int	get_compile_count(t_coder *coder)
{
	int	value;

	pthread_mutex_lock(&coder->state_mutex);
	value = coder->compile_count;
	pthread_mutex_unlock(&coder->state_mutex);
	return (value);
}
