/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdfaddo <abdfaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 17:16:54 by abdfaddo          #+#    #+#             */
/*   Updated: 2026/03/24 17:16:55 by abdfaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	print_error(char *message)
{
	if (message)
	{
		write(2, "Error: ", 7);
		write(2, message, strlen(message));
		write(2, "\n", 1);
	}
	else
		write(2, "Error\n", 6);
	return (0);
}
