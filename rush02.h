/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rush02.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paprathu <paprathu@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/24 21:50:48 by paprathu          #+#    #+#             */
/*   Updated: 2026/05/24 21:50:48 by paprathu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RUSH02_H
# define RUSH02_H

# include <fcntl.h>
# include <stdlib.h>
# include <unistd.h>

typedef struct s_dict
{
	char	*key;
	char	*value;
	int		is_en;
}	t_dict;

int		get_inputs(int argc, char **argv, char **dict_file, char **num_str);
int		check_invalid_input(char *argv);
char	*get_val(char *str);
int		free_key_err(char *key);
void	*free_dict_err(t_dict *dict, int count, int fd);
int		parse_line(char *line, t_dict *entry);
void	run_standard_input_mode(t_dict *dict, int size);
void	run_normal_mode(t_dict *dict, int size, char *num_str);
char	*find_in_dict(t_dict *dict, int size, char *key);
int		print_three_digits(t_dict *dict, int size, char *str);
t_dict	*parse_dict(char *file_path, int *size);
int		ft_strlen(char *str);
int		count_lines(char *file_path);
void	write_space_or_comma(t_dict *dict);
void	handle_zero(t_dict *dict, int size);
char	*make_suffix(int zero_count);
void	get_chunk(char *num_str, char *chunk, int len, int groups);
int		check_all_keys(t_dict *dict, int size, char *num_str);
char	*make_suffix(int zero_count);

#endif
