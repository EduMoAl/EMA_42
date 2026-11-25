/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 11:51:31 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/10 13:27:12 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
/* # include <stdio.h> */
/* # include <string.h> */
/* # include <ctype.h> */

t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *))
{
	t_list	*head;
	t_list	*new;
	void	*content;

	head = NULL;
	if (!f || !del)
		return (NULL);
	while (lst)
	{
		content = f(lst->content);
		new = ft_lstnew(content);
		if (!new)
		{
			del(content);
			ft_lstclear(&head, del);
			return (NULL);
		}
		ft_lstadd_back(&head, new);
		lst = lst->next;
	}
	return (head);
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

static void	*dup_upper(void *p)
{
	char	*s;
	int		i;

	s = strdup(p);
	i = 0;
	while (s[i])
	{
		s[i] = toupper(s[i]);
		i++;
	}
	return (s);
}

int	main(void)
{
	t_list	*l;
	t_list	*m;

	l = NULL;
	ft_lstadd_back(&l, ft_lstnew(strdup("a")));
	ft_lstadd_back(&l, ft_lstnew(strdup("b")));
	ft_lstadd_back(&l, ft_lstnew(strdup("c")));
	m = ft_lstmap(l, dup_upper, del);
	print_list("original (esp. a b c)", l);
	print_list("mapeada  (esp. A B C)", m);
	ft_lstclear(&l, del);
	ft_lstclear(&m, del);
	return (0);
}
*/
