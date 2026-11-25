/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_front.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 10:15:33 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/10 10:20:21 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
/* # include <stdio.h> */
/* # include <string.h> */

void	ft_lstadd_front(t_list **lst, t_list *new)
{
	if (!lst || !new)
		return ;
	new->next = *lst;
	*lst = new;
}

/*
static void	del(void *p)
{
	free(p);
}

static void	print_list(char *name, t_list *l)
{
	printf("%s:", name);
	while (l)
	{
		printf(" %s", (char *)l->content);
		l = l->next;
	}
	printf("\n");
}

int	main(void)
{
	t_list	*l;

	l = NULL;
	ft_lstadd_front(&l, ft_lstnew(strdup("c")));
	ft_lstadd_front(&l, ft_lstnew(strdup("b")));
	ft_lstadd_front(&l, ft_lstnew(strdup("a")));
	print_list("lista (esp. a b c)", l);
	ft_lstclear(&l, del);
	return (0);
}
*/
