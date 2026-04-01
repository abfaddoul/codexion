/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdfaddo <abdfaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/25 18:15:06 by abdfaddo          #+#    #+#             */
/*   Updated: 2026/03/25 18:15:07 by abdfaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "scheduler.h"
#include "codexion.h"

static void	swap(t_request *a, t_request *b)
{
	t_request	tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

static void	heapify_up(t_scheduler *sched, int index)
{
	int	parent;

	while (index > 0)
	{
		parent = (index - 1) / 2;
		if (compare_requests(sched,
				&sched->queue[index],
				&sched->queue[parent]) >= 0)
			break ;
		swap(&sched->queue[index], &sched->queue[parent]);
		index = parent;
	}
}

static void	heapify_down(t_scheduler *sched, int index)
{
	int	left;
	int	right;
	int	smallest;

	while (1)
	{
		left = index * 2 + 1;
		right = index * 2 + 2;
		smallest = index;
		if (left < sched->size
			&& compare_requests(sched,
				&sched->queue[left],
				&sched->queue[smallest]) < 0)
			smallest = left;
		if (right < sched->size
			&& compare_requests(sched,
				&sched->queue[right],
				&sched->queue[smallest]) < 0)
			smallest = right;
		if (smallest == index)
			break ;
		swap(&sched->queue[index], &sched->queue[smallest]);
		index = smallest;
	}
}

int	heap_push(t_scheduler *sched, t_request req)
{
	if (sched->size >= sched->capacity)
		return (0);
	sched->queue[sched->size] = req;
	heapify_up(sched, sched->size);
	sched->size++;
	return (1);
}

int	heap_pop(t_scheduler *sched, t_request *out)
{
	if (sched->size == 0)
		return (0);
	*out = sched->queue[0];
	sched->queue[0] = sched->queue[sched->size - 1];
	sched->size--;
	heapify_down(sched, 0);
	return (1);
}
