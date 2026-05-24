/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_helpers.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jparteep <jparteep@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/24 23:36:24 by jparteep          #+#    #+#             */
/*   Updated: 2026/05/24 23:36:24 by jparteep         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "rush02.h"

void	write_space_or_comma(t_dict *dict)
{
	if (dict[0].is_en)
		write(1, ", ", 2);
	else
		write(1, " ", 1);
}

void	handle_zero(t_dict *dict, int size)
{
	char	*zero_val;

	zero_val = find_in_dict(dict, size, "0");
	if (zero_val)
	{
		write(1, zero_val, ft_strlen(zero_val));
		write(1, "\n", 1);
	}
	else
		write(1, "Dict Error\n", 11);
}

static int	check_tens_units(t_dict *dict, int size, char *chunk)
{
	char	tmp[3];

	if (chunk[1] == '1')
	{
		tmp[0] = chunk[1];
		tmp[1] = chunk[2];
		tmp[2] = '\0';
		return (find_in_dict(dict, size, tmp) != NULL);
	}
	if (chunk[1] != '0')
	{
		tmp[0] = chunk[1];
		tmp[1] = '0';
		tmp[2] = '\0';
		if (!find_in_dict(dict, size, tmp))
			return (0);
	}
	if (chunk[2] != '0')
	{
		tmp[0] = chunk[2];
		tmp[1] = '\0';
		return (find_in_dict(dict, size, tmp) != NULL);
	}
	return (1);
}

static int	check_group_keys(t_dict *dict, int size, char *chunk, int groups)
{
	char	*s_key;
	char	tmp[2];

	if (chunk[0] == '0' && chunk[1] == '0' && chunk[2] == '0')
		return (1);
	if (groups > 1)
	{
		s_key = make_suffix((groups - 1) * 3);
		if (!find_in_dict(dict, size, s_key))
			return (free(s_key), 0);
		free(s_key);
	}
	if (chunk[0] != '0')
	{
		tmp[0] = chunk[0];
		tmp[1] = '\0';
		if (!find_in_dict(dict, size, tmp) || !find_in_dict(dict, size, "100"))
			return (0);
	}
	return (check_tens_units(dict, size, chunk));
}

int	check_all_keys(t_dict *dict, int size, char *num_str)
{
	int		groups;
	char	chunk[4];

	if (num_str[0] == '0' && num_str[1] == '\0')
		return (find_in_dict(dict, size, "0") != NULL);
	groups = (ft_strlen(num_str) + 2) / 3;
	while (groups > 0)
	{
		get_chunk(num_str, chunk, ft_strlen(num_str), groups);
		if (!check_group_keys(dict, size, chunk, groups))
			return (0);
		groups--;
	}
	return (1);
}
