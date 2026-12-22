static int enablegaps = 1;

void
setgaps(int oh, int ov, int ih, int iv)
{
	if (!selmon)
		return;
	selmon->gappoh = MAX(oh, 0);
	selmon->gappov = MAX(ov, 0);
	selmon->gappih = MAX(ih, 0);
	selmon->gappiv = MAX(iv, 0);
	arrange(selmon);
}

void
togglegaps(const Arg *arg)
{
	Monitor *m;

	enablegaps = !enablegaps;
	wl_list_for_each(m, &mons, link)
		arrange(m);
}

void
defaultgaps(const Arg *arg)
{
	setgaps(gappoh, gappov, gappih, gappiv);
}

#define INCRGAPS(NAME, OH, OV, IH, IV) \
void \
NAME(const Arg *arg) \
{ \
	if (selmon) \
		setgaps(selmon->gappoh + (OH) * arg->i, selmon->gappov + (OV) * arg->i, \
			selmon->gappih + (IH) * arg->i, selmon->gappiv + (IV) * arg->i); \
}

INCRGAPS(incrgaps,   1, 1, 1, 1)
INCRGAPS(incrigaps,  0, 0, 1, 1)
INCRGAPS(incrogaps,  1, 1, 0, 0)
INCRGAPS(incrohgaps, 1, 0, 0, 0)
INCRGAPS(incrovgaps, 0, 1, 0, 0)
INCRGAPS(incrihgaps, 0, 0, 1, 0)
INCRGAPS(incrivgaps, 0, 0, 0, 1)

/* Get the gaps and the number of tiled clients of a monitor */
void
getgaps(Monitor *m, int *oh, int *ov, int *ih, int *iv, int *n)
{
	Client *c;

	*n = 0;
	wl_list_for_each(c, &clients, link)
		if (TILED(c, m))
			(*n)++;

	*oh = enablegaps ? m->gappoh : 0;
	*ov = enablegaps ? m->gappov : 0;
	if (*n == 1 && enablegaps)
		*ov = m->smartov; /* see ultrawide.c */
	*ih = enablegaps ? m->gappih : 0;
	*iv = enablegaps ? m->gappiv : 0;
}
