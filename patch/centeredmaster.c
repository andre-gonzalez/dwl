void
centeredmaster(Monitor *m)
{
	int i = 0, n, nm, nl, nr, oh, ov, ih, iv, s, h;
	int mx, my, mw, mh, lx, ly, lh, rx, ry, rh, sw = 0;
	Client *c;

	getgaps(m, &oh, &ov, &ih, &iv, &n);
	if (n == 0)
		return;

	/* clients in the master area, and in the stacks left and right of it */
	nm = m->nmaster ? MIN(n, m->nmaster) : n;
	nl = (n - nm) / 2;
	nr = n - nm - nl;

	mx = lx = rx = m->w.x + ov;
	my = ly = ry = m->w.y + oh;
	mw = m->w.width - 2 * ov;
	mh = m->w.height - 2 * oh - ih * (nm - 1);
	lh = m->w.height - 2 * oh - ih * (nl - 1);
	rh = m->w.height - 2 * oh - ih * (nr - 1);

	if (nl) {
		/* ||<-S->|<---M--->|<-S->|| */
		mw = (int)((float)(m->w.width - 2 * ov - 2 * iv) * m->mfact);
		sw = (m->w.width - mw - 2 * ov - 2 * iv) / 2;
		mx += sw + iv;
	} else if (nr) {
		/* ||<---M--->|<-S->|| */
		mw = (int)((float)(mw - iv) * m->mfact);
		sw = m->w.width - mw - iv - 2 * ov;
	}
	rx = mx + mw + iv;

	wl_list_for_each(c, &clients, link) {
		if (!TILED(c, m))
			continue;
		if (i < nm) {
			h = SHARE(mh, nm, i);
			resize(c, (struct wlr_box){mx, my, mw, h}, 0);
			my += c->geom.height + ih;
		} else if ((s = i - nm) % 2) {
			h = SHARE(lh, nl, s / 2);
			resize(c, (struct wlr_box){lx, ly, sw, h}, 0);
			ly += c->geom.height + ih;
		} else {
			h = SHARE(rh, nr, s / 2);
			resize(c, (struct wlr_box){rx, ry, sw, h}, 0);
			ry += c->geom.height + ih;
		}
		i++;
	}
}
