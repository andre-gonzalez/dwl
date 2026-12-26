/* The bar runs statuscmd (dwmblocks -0) and shows each text that it writes. A
 * zero byte ends a text.
 *
 * A byte below ' ' in the text starts a block and is its signal number. A click
 * on a block sends SIGRTMIN + that number with the mouse button as value. */
static char rawstext[1024]; /* with the signal bytes */
static char statusbuf[1024];
static size_t statuslen;
static time_t statusstart;

void
startstatus(void)
{
	int fds[2];

	if (pipe(fds) < 0)
		die("pipe:");
	fcntl(fds[0], F_SETFD, FD_CLOEXEC);
	fcntl(fds[1], F_SETFD, FD_CLOEXEC);
	if ((statuspid = spawncmd(&statuscmd, fds[1])) < 0)
		die("fork:");
	close(fds[1]);
	statuslen = 0;
	statusstart = time(NULL);
	status_event_source = wl_event_loop_add_fd(event_loop, fds[0],
			WL_EVENT_READABLE, statusin, NULL);
}

int
statusin(int fd, unsigned int mask, void *data)
{
	char *text, *end, *in, *out;
	ssize_t n = read(fd, statusbuf + statuslen, sizeof(statusbuf) - statuslen);

	if (n < 0 && (errno == EAGAIN || errno == EINTR))
		return 0;
	if (n <= 0) {
		wl_event_source_remove(status_event_source);
		status_event_source = NULL;
		close(fd);
		statuspid = -1;
		/* Start it again after a manual stop, but not in a fast loop */
		if (time(NULL) - statusstart > 2)
			startstatus();
		return 0;
	}

	statuslen += (size_t)n;
	if (!(end = memrchr(statusbuf, '\0', statuslen))) {
		if (statuslen == sizeof(statusbuf))
			statuslen = 0; /* too long, drop it */
		return 0;
	}

	/* Show the last complete text, keep what follows it */
	text = memrchr(statusbuf, '\0', (size_t)(end - statusbuf));
	text = text ? text + 1 : statusbuf;
	memcpy(rawstext, text, strlen(text) + 1);
	statuslen -= (size_t)(end + 1 - statusbuf);
	memmove(statusbuf, end + 1, statuslen);

	for (in = rawstext, out = stext; *in; in++)
		if ((unsigned char)*in >= ' ')
			*out++ = *in;
	*out = '\0';
	drawbars();
	return 0;
}

/* Get the signal of the block at x pixels from the start of the status text */
int
statussigat(Monitor *m, int x)
{
	char text[sizeof(rawstext)], *start = text, *p, ch;
	int sig = 0, w = 0;

	memcpy(text, rawstext, sizeof(text));
	for (p = text; ; p++) {
		if ((unsigned char)*p >= ' ')
			continue;
		ch = *p;
		*p = '\0';
		w += (int)drwl_font_getwidth(m->drw, start);
		if (w >= x || !ch)
			return sig;
		sig = ch;
		start = p + 1;
	}
}

void
sigstatusbar(const Arg *arg)
{
	if (statussig > 0 && statuspid > 0)
		sigqueue(statuspid, SIGRTMIN + statussig, (union sigval){.sival_int = arg->i});
}
