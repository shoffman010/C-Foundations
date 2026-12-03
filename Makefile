PROJECTS := libft ft_printf get_next_line

all test clean fclean:
	@set -e; for dir in $(PROJECTS); do $(MAKE) -C "$$dir" $@; done

.PHONY: all test clean fclean
