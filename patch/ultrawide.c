/* Ultra-wide mode.
 *
 * A single window on a tag spans the whole window area, which is fine on the
 * laptop panel but leaves an unreadably wide window on the ultra-wide monitor.
 * m->smartov is the outer gap getgaps() hands out when exactly one client is
 * tiled: 0 keeps the full width, ultrawide_ov leaves a margin on each side.
 *
 * updatemons() calls setsmartov() when the width of the monitor changes, so
 * docking and undocking picks the right mode on its own. A change of the width
 * discards a manual toggleultrawide().
 */
void
setsmartov(Monitor *m)
{
	m->smartov = m->m.width >= ultrawide_minw ? ultrawide_ov : 0;
}

void
toggleultrawide(const Arg *arg)
{
	if (!selmon)
		return;
	selmon->smartov = selmon->smartov ? 0 : ultrawide_ov;
	arrange(selmon);
}
