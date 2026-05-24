/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   logic_adapt.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jparteep <jparteep@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/24 23:19:37 by jparteep          #+#    #+#             */
/*   Updated: 2026/05/24 23:19:41 by jparteep         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "rush02.h"

void	get_chunk(char *num_str, char *chunk, int len, int groups)
{
	int	start;
	int	c;

	start = len - (groups * 3);
	c = 0;
	while (c < 3)
	{
		if (start < 0)
			chunk[c] = '0';
		else
			chunk[c] = num_str[start];
		start++;
		c++;
	}
	chunk[3] = '\0';
}

static int	process_group(t_dict *dict, int size, char *chunk, int groups)
{
	char	*suf;
	char	*s_key;

	suf = NULL;
	if (!(chunk[0] == '0' && chunk[1] == '0' && chunk[2] == '0'))
	{
		if (groups > 1)
		{
			s_key = make_suffix((groups - 1) * 3);
			suf = find_in_dict(dict, size, s_key);
			free(s_key);
		}
		print_three_digits(dict, size, chunk);
		if (suf)
		{
			write(1, " ", 1);
			write(1, suf, ft_strlen(suf));
		}
	}
	return (1);
}

static int	handle_exact_or_error(t_dict *dict, int size, char *num_str)
{
	char	*exact;

	exact = find_in_dict(dict, size, num_str);
	if (exact)
	{
		write(1, exact, ft_strlen(exact));
		write(1, "\n", 1);
		return (2);
	}
	if (!check_all_keys(dict, size, num_str))
	{
		write(1, "Dict Error\n", 11);
		return (0);
	}
	return (1);
}

void	run_normal_mode(t_dict *dict, int size, char *num_str)
{
	int		groups;
	int		max_g;
	char	chunk[4];

	groups = handle_exact_or_error(dict, size, num_str);
	if (groups == 0 || groups == 2)
		return ;
	max_g = (ft_strlen(num_str) + 2) / 3;
	groups = max_g;
	while (groups > 0)
	{
		get_chunk(num_str, chunk, ft_strlen(num_str), groups);
		if (groups < max_g && !(chunk[0] == '0'
				&& chunk[1] == '0' && chunk[2] == '0'))
			write_space_or_comma(dict);
		process_group(dict, size, chunk, groups);
		groups--;
	}
	write(1, "\n", 1);
}

void	run_standard_input_mode(t_dict *dict, int size)
{
	char	buf;
	int		i;
	char	input[4096];

	i = 0;
	while (read(0, &buf, 1) > 0)
	{
		if (buf == '\n')
		{
			input[i] = '\0';
			if (check_invalid_input(input) != 0)
				run_normal_mode(dict, size, input);
			else
				write(1, "Error\n", 6);
			i = 0;
		}
		else if (i < 4095)
			input[i++] = buf;
	}
}
