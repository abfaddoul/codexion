/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdfaddo <abdfaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/25 21:58:31 by abdfaddo          #+#    #+#             */
/*   Updated: 2026/03/25 21:58:32 by abdfaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "scheduler.h"
#include "coder.h"
#include "safe_access.h"
#include "time_utils.h"

t_request	create_request(t_coder *coder)
{
	t_request	req;
	long		last_start;

	last_start = get_last_compile_start(coder);
	if (last_start == 0)
		last_start = coder->sim->start_time;
	req.coder = coder;
	req.request_time = get_time_ms();
	req.deadline = last_start + coder->sim->config.time_to_burnout;
	req.sequence = 0;
	return (req);
}

int	enqueue_request(t_scheduler *sched, t_request req)
{
	pthread_mutex_lock(&sched->mutex);
	req.sequence = sched->next_sequence++;
	if (!queue_push(sched, req))
	{
		pthread_mutex_unlock(&sched->mutex);
		return (0);
	}
	pthread_cond_broadcast(&sched->cond);
	pthread_mutex_unlock(&sched->mutex);
	return (1);
}

int	dequeue_request(t_scheduler *sched, t_request *out)
{
	int	ok;

	pthread_mutex_lock(&sched->mutex);
	ok = queue_pop(sched, out);
	pthread_mutex_unlock(&sched->mutex);
	return (ok);
}

int	peek_request(t_scheduler *sched, t_request *out)
{
	int	ok;

	pthread_mutex_lock(&sched->mutex);
	ok = queue_peek(sched, out);
	pthread_mutex_unlock(&sched->mutex);
	return (ok);
}

int	pop_if_top_is_coder(t_scheduler *sched, t_coder *coder, t_request *out)
{
	t_request	top;
	int			ok;

	pthread_mutex_lock(&sched->mutex);
	ok = queue_peek(sched, &top);
	if (!ok || top.coder != coder)
	{
		pthread_mutex_unlock(&sched->mutex);
		return (0);
	}
	ok = queue_pop(sched, out);
	pthread_mutex_unlock(&sched->mutex);
	return (ok);
}
