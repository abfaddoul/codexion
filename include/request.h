/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   request.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdfaddo <abdfaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 11:32:23 by abdfaddo          #+#    #+#             */
/*   Updated: 2026/03/24 11:32:27 by abdfaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef REQUEST_H
# define REQUEST_H

typedef struct s_coder	t_coder;

typedef struct s_request
{
	t_coder	*coder;
	long	request_time;
	long	deadline;
	long	sequence;
}	t_request;

#endif
