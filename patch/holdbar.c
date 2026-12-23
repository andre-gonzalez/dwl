/* Show a hidden bar over the windows while the hold key is down. */
void
holdbar(int hold)
{
	Monitor *m;

	if (hold) {
		if (!selmon || selmon->showbar)
			return;
		selmon->showbar = 2;
		wlr_scene_node_reparent(&selmon->bar->node, layers[LyrTop]);
		wlr_scene_node_set_enabled(&selmon->bar->node, selmon->wlr_output->enabled);
		drawbar(selmon);
		return;
	}

	/* Check every monitor, not only selmon: the focus can move to another
	 * monitor while the hold key is down */
	wl_list_for_each(m, &mons, link) {
		if (m->showbar != 2)
			continue;
		m->showbar = 0;
		wlr_scene_node_set_enabled(&m->bar->node, 0);
		wlr_scene_node_reparent(&m->bar->node, layers[LyrBottom]);
	}
}
