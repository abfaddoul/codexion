/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   logger.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdfaddo <abdfaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 11:51:06 by abdfaddo          #+#    #+#             */
/*   Updated: 2026/03/24 11:51:11 by abdfaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LOGGER_H
# define LOGGER_H

typedef struct s_simulation	t_simulation;
typedef struct s_coder		t_coder;

void	log_event(t_simulation *sim, t_coder *coder, char *message);
void	log_burnout(t_simulation *sim, t_coder *coder);

#endif
