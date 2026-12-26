/* Show a client that asks for attention (xdg-activation) on the current tag,
 * above the other windows. It does not get the keyboard: a key that the user
 * presses at this moment must not answer a question in that window. */
void
showonrequest(Client *c)
{
	Client *sel = focustop(selmon);

	/* The focused client stays on top of the focus stack */
	wl_list_remove(&c->flink);
	wl_list_insert(sel ? &sel->flink : &fstack, &c->flink);

	if (c->mon != selmon || !VISIBLEON(c, selmon)) {
		setmon(c, selmon, 0);
		c->tags = selmon->tagset[selmon->seltags];
		center(c, &selmon->w);
		resize(c, c->geom, 0);
	}
	if (sel) {
		c->isurgent = 1;
		client_set_border_color(c, (float[])COLOR(bordercolor(c, SchemeUrg)));
	} else {
		focusclient(c, 1);
	}
	arrange(selmon);
	wlr_scene_node_raise_to_top(&c->scene->node);
	drawbars();
}
