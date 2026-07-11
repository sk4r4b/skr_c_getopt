/*
** p4p1: http://leosmith.wtf/
** Created on: Tue 07 Jul 2026 01:15:15 PM CEST
** getopt.c
** File description:
** <..>
*/


#include "getopt.h"

static int				in_optstring(char ch, char const *optstring)
{
	for (unsigned int i = 0; optstring[i]; i++) {
		if (optstring[i] == ch && optstring[i + 1] == ':')
			return		(2);
		if (optstring[i] == ch)
			return		(1);
	}
	return				(0);
}

static int				is_opt(char *arg)
{
	return				(arg[0] == '-' && arg[1] != '\0' && arg[1] != '-');
}

static int				is_terminator(char *arg)
{
	return				(arg[0] == '-' && arg[1] == '-' && arg[2] == '\0');
}

static void				push_to_end(int argc, char **argv, int index)
{
	char				*tmp = argv[index];
	int					i = index;

	while (i < argc - 1) {
		argv[i] = argv[i + 1];
		i++;
	}
	argv[argc - 1] = tmp;
}

void					sk4r4b_getopt_init(struct getopt_ctx *ctx)
{
	ctx->optind = 1;
	ctx->sp = 1;
	ctx->non_opt_count = 0;
	ctx->optopt = 0;
	ctx->optarg = 0;
}

int						sk4r4b_getopt(struct getopt_ctx *ctx, int argc, char **argv, char const *optstr)
{
	char				ch;
	int					res;

	while (ctx->optind < argc) {
		if (is_terminator(argv[ctx->optind])) {
			ctx->optind++;
			return		(-1);
		}
		if (!is_opt(argv[ctx->optind])) {
			push_to_end(argc, argv, ctx->optind);
			ctx->non_opt_count++;
			if (ctx->non_opt_count >= argc - ctx->optind)
				return	(-1);
			continue;
		}
		ctx->non_opt_count = 0;
		ch  = argv[ctx->optind][ctx->sp];
		res = in_optstring(ch, optstr);
		if (res == 0) {
			ctx->optopt = ch;
			ctx->sp++;
			if (argv[ctx->optind][ctx->sp] == '\0') {
				ctx->optind++;
				ctx->sp = 1;
			}
			return		('?');
		}
		if (res == 2) {
			if (argv[ctx->optind][ctx->sp + 1] != '\0') {
				ctx->optarg = &argv[ctx->optind][ctx->sp + 1];
				ctx->optind++;
				ctx->sp = 1;
				return	(ch);
			}
			ctx->optarg = argv[ctx->optind + 1];
			ctx->optind += 2;
			ctx->sp     = 1;
			return		(ch);
		}
		ctx->sp++;
		if (argv[ctx->optind][ctx->sp] == '\0') {
			ctx->optind++;
			ctx->sp = 1;
		}
		return			(ch);
	}
	return				(-1);
}
