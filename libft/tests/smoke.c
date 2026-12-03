#include "libft.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    char bytes[] = "abcdef";
    char **pieces;
    int first = 12;
    int second = 7;
    t_list *list = NULL;
    t_list *node;

    assert(ft_strlen("Libft") == 5);
    assert(ft_memmove(bytes + 1, bytes, 5) == bytes + 1);
    assert(strcmp(bytes, "aabcde") == 0);
    pieces = ft_split("::hello:there::", ':');
    assert(pieces && pieces[0] && pieces[1] && !pieces[2]);
    assert(strcmp(pieces[0], "hello") == 0);
    assert(strcmp(pieces[1], "there") == 0);
    free(pieces[0]);
    free(pieces[1]);
    free(pieces);

    node = ft_lstnew(&first);
    assert(node);
    ft_lstadd_back(&list, node);
    node = ft_lstnew(&second);
    assert(node);
    ft_lstadd_back(&list, node);
    assert(ft_lstsize(list) == 2);
    assert(ft_lstlast(list)->content == &second);
    free(list->next);
    free(list);
    puts("PASS: strings, overlapping memory, split and list ownership");
    return 0;
}
