/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   acquire_3.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdfaddo <abdfaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/28 16:38:33 by abdfaddo          #+#    #+#             */
/*   Updated: 2026/03/28 16:38:34 by abdfaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "dongle.h"
#include "coder.h"
#include "scheduler.h"
#include "safe_access.h"
#include "codexion.h"

int	wait_for_turn(t_coder *coder, t_scheduler *sched)
{
	t_request	top;

	while (!get_stop(coder->sim))
	{
		if (queue_peek(sched, &top) && top.coder == coder)
			return (1);
		pthread_cond_wait(&sched->cond, &sched->mutex);
	}
	return (0);
}

void	wait_briefly(t_scheduler *sched)
{
	pthread_mutex_unlock(&sched->mutex);
	usleep(1000);
	pthread_mutex_lock(&sched->mutex);
}

int	enqueue_request_locked(t_scheduler *sched, t_request req)
{
	req.sequence = sched->next_sequence++;
	return (queue_push(sched, req));
}
