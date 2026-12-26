/* Move all visible windows to another monitor. */
void
tagallmon(const Arg *arg)
{
	Client *c;
	Monitor *from = selmon, *to;

	if (!selmon || (to = dirtomon(arg->i)) == from)
		return;
	/* setmon() does not change the order of the clients list */
	wl_list_for_each(c, &clients, link)
		if (VISIBLEON(c, from))
			setmon(c, to, 0);
}
