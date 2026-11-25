/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstdelone.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 10:51:37 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/10 10:57:45 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
/* # include <stdio.h> */
/* # include <string.h> */

void	ft_lstdelone(t_list *lst, void (*del)(void *))
{
	if (!lst)
		return ;
	if (del)
		del(lst->content);
	free(lst);
}

/*
static void	del(void *p)
{
	free(p);
}

int	main(void)
{
	t_list	*l;

	l = ft_lstnew(strdup("borrame"));
	ft_lstdelone(l, del);
	printf("borrado (comprueba con valgrind que no hay leaks)\n");
	return (0);
}
*/
