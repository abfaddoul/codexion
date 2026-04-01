/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   request_queue.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdfaddo <abdfaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/25 21:38:59 by abdfaddo          #+#    #+#             */
/*   Updated: 2026/03/25 21:39:00 by abdfaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "scheduler.h"
#include "codexion.h"

static int	resize_queue(t_scheduler *sched)
{
	t_request	*new_queue;
	int			new_capacity;
	int			i;

	if (sched->capacity == 0)
		new_capacity = 8;
	else
		new_capacity = sched->capacity * 2;
	new_queue = malloc(sizeof(t_request) * new_capacity);
	if (!new_queue)
		return (0);
	i = 0;
	while (i < sched->size)
	{
		new_queue[i] = sched->queue[i];
		i++;
	}
	free(sched->queue);
	sched->queue = new_queue;
	sched->capacity = new_capacity;
	return (1);
}

int	queue_push(t_scheduler *sched, t_request req)
{
	if (sched->size >= sched->capacity)
	{
		if (!resize_queue(sched))
			return (0);
	}
	return (heap_push(sched, req));
}

int	queue_pop(t_scheduler *sched, t_request *out)
{
	return (heap_pop(sched, out));
}

int	queue_peek(t_scheduler *sched, t_request *out)
{
	return (heap_peek(sched, out));
}
