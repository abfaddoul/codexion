/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   comparator.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdfaddo <abdfaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/25 17:12:16 by abdfaddo          #+#    #+#             */
/*   Updated: 2026/03/25 17:12:17 by abdfaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "scheduler.h"

static int	compare_fifo(t_request *a, t_request *b)
{
	if (a->request_time < b->request_time)
		return (-1);
	if (a->request_time > b->request_time)
		return (1);
	if (a->sequence < b->sequence)
		return (-1);
	if (a->sequence > b->sequence)
		return (1);
	return (0);
}

static int	compare_edf(t_request *a, t_request *b)
{
	if (a->deadline < b->deadline)
		return (-1);
	if (a->deadline > b->deadline)
		return (1);
	if (a->sequence < b->sequence)
		return (-1);
	if (a->sequence > b->sequence)
		return (1);
	return (0);
}

int	compare_requests(t_scheduler *scheduler, t_request *a, t_request *b)
{
	if (scheduler->policy == FIFO)
		return (compare_fifo(a, b));
	return (compare_edf(a, b));
}
