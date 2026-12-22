/* No border on a lone tiled window and in the monocle layout. */
unsigned int
borderwidth(Client *c)
{
	Client *w;
	int n = 0;

	if (c->isfullscreen)
		return 0;
	if (c->isfloating || !c->mon->lt[c->mon->sellt]->arrange)
		return borderpx;
	if (!VISIBLEON(c, c->mon))
		return c->bw; /* arrange() sets it when the window shows again */
	if (c->mon->lt[c->mon->sellt]->arrange == monocle)
		return 0;
	wl_list_for_each(w, &clients, link)
		if (TILED(w, c->mon))
			n++;
	return n > 1 ? borderpx : 0;
}

uint32_t
bordercolor(Client *c, int scheme)
{
	return colors[scheme][c->isfloating ? ColFloat : ColBorder];
}
