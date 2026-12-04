/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-kelk <sel-kelk@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 09:27:36 by sel-kelk          #+#    #+#             */
/*   Updated: 2026/12/02 09:27:36 by sel-kelk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CHECKER_BONUS_H
# define CHECKER_BONUS_H

#include "../include/push_swap.h"
#include "../src/Libft/libft.h"
#include "./GET_NEXT_LINE/get_next_line.h"
#include "../src/Printf/ft_printf.h"

int		read_instructions(t_list **lines);
void	free_lines(t_list *lines);
int		is_valid_instruction(const char *line);
int		exec_instruction(t_ps *ps, const char *line);
int		checker_is_sorted(t_stack *a);

#endif