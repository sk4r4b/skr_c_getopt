/*
** p4p1: http://p4p1.github.io/
** Created on: Mon 06 Jul 2026 09:22:02 PM CEST
** getopt.h
** File description:
** <..>
*/

#ifndef SKARAB_GETOPT_H_
#define SKARAB_GETOPT_H_

#include "sk4r4b.h"

#define getopt_strlen sk4r4b_strlen

#define getopt_malloc sk4r4b_malloc
#define getopt_free sk4r4b_free
#define getopt_memset sk4r4b_memset

struct getopt_ctx {
	int				optind;
	int				sp;
	int				non_opt_count;
	char			*optarg;
	char			optopt;
};

int					sk4r4b_getopt(struct getopt_ctx *, int, char **, char const *);
void				sk4r4b_getopt_init(struct getopt_ctx *ctx);

#endif
