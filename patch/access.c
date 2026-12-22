/* Access check for the protocols that can capture the screen, read the
 * clipboard, inject keys, or draw over other windows.
 *
 * Every client sees the globals in safeglobals. A global in privglobals is
 * visible only to a client that has its access class, and any other global is
 * hidden and logged, so a protocol that a later wlroots adds stays closed until
 * it is in a list.
 *
 * A client gets its access from how it was started. dwl starts each command of
 * config.h in a new session (setsid), and the access belongs to that session:
 *
 * - all processes of the command have it, also after their parent exits
 * - a process can leave its session but it cannot join another one
 * - dwl keeps the exited session leader as a zombie until the session is empty,
 *   so the kernel cannot give the number of the session to another process
 *
 * The clipboard needs one more rule, because Wayland gives it to the client that
 * has the keyboard focus, and a new window gets the focus. A client sees the
 * selection only after a key press or a click in one of its windows. Without
 * this rule a program could open a small window for a moment and read it.
 */
typedef struct Grant {
	pid_t sid;
	unsigned int access;
	int busy; /* other processes of the session are alive */
	struct Grant *next;
} Grant;

typedef struct {
	struct wl_listener destroy;
	unsigned int access;
	int input; /* the user pressed a key or a button in a window of the client */
} ClientAccess;

static const char *const safeglobals[] = {
	"org_kde_kwin_server_decoration_manager",
	"wl_compositor",
	"wl_data_device_manager",
	"wl_drm",
	"wl_output",
	"wl_seat",
	"wl_shm",
	"wl_subcompositor",
	"wp_alpha_modifier_v1",
	"wp_cursor_shape_manager_v1",
	"wp_fractional_scale_manager_v1",
	"wp_linux_drm_syncobj_manager_v1",
	"wp_presentation",
	"wp_single_pixel_buffer_manager_v1",
	"wp_viewporter",
	"xdg_activation_v1",
	"xdg_wm_base",
	"zwp_idle_inhibit_manager_v1",
	"zwp_linux_dmabuf_v1",
	"zwp_pointer_constraints_v1",
	"zwp_primary_selection_device_manager_v1",
	"zwp_relative_pointer_manager_v1",
	"zwp_text_input_manager_v3",
	"zxdg_decoration_manager_v1",
	"zxdg_output_manager_v1",
};

static const struct {
	const char *name;
	unsigned int access;
} privglobals[] = {
	{ "zwlr_layer_shell_v1",                                    AccMenu },
	{ "ext_foreign_toplevel_image_capture_source_manager_v1",   AccScreen },
	{ "ext_foreign_toplevel_list_v1",                           AccScreen },
	{ "ext_image_copy_capture_manager_v1",                      AccScreen },
	{ "ext_output_image_capture_source_manager_v1",             AccScreen },
	{ "zwlr_export_dmabuf_manager_v1",                          AccScreen },
	{ "zwlr_screencopy_manager_v1",                             AccScreen },
	{ "ext_data_control_manager_v1",                            AccClipboard },
	{ "zwlr_data_control_manager_v1",                           AccClipboard },
	{ "zwlr_virtual_pointer_manager_v1",                        AccInput },
	{ "zwp_input_method_manager_v2",                            AccInput },
	{ "zwp_virtual_keyboard_manager_v1",                        AccInput },
	{ "ext_session_lock_manager_v1",                            AccLock },
	{ "zwlr_gamma_control_manager_v1",                          AccOutput },
	{ "zwlr_output_manager_v1",                                 AccOutput },
	{ "zwlr_output_power_manager_v1",                           AccOutput },
	{ "ext_idle_notifier_v1",                                   AccIdle },
};

static Grant *grants;
static struct wl_listener client_created = {.notify = clientcreated};

/* Get the access of a new client from the session of its process */
static unsigned int
peeraccess(struct wl_client *client)
{
	int pidfd = -1;
	unsigned int access = 0;
	socklen_t len = sizeof(pidfd);
	pid_t pid, sid;
	Grant *g;

	wl_client_get_credentials(client, &pid, NULL, NULL);
	if (getsockopt(wl_client_get_fd(client), SOL_SOCKET, SO_PEERPIDFD, &pidfd, &len) < 0)
		return 0;
	if ((sid = getsid(pid)) > 0)
		for (g = grants; g; g = g->next)
			if (g->sid == sid)
				access = g->access;
	/* A process that is alive now had this pid all the time */
	if (poll(&(struct pollfd){.fd = pidfd, .events = POLLIN}, 1, 0) != 0)
		access = 0;
	close(pidfd);
	return access;
}

void
clientcreated(struct wl_listener *listener, void *data)
{
	struct wl_client *client = data;
	ClientAccess *a = ecalloc(1, sizeof(*a));

	reap();
	a->access = peeraccess(client);
	a->destroy.notify = clientdestroyed;
	wl_client_add_destroy_late_listener(client, &a->destroy);
}

void
clientdestroyed(struct wl_listener *listener, void *data)
{
	ClientAccess *a = wl_container_of(listener, a, destroy);
	free(a);
}

static ClientAccess *
getaccess(const struct wl_client *client)
{
	ClientAccess *a;
	struct wl_listener *l = wl_client_get_destroy_late_listener((struct wl_client *)client,
			clientdestroyed);
	return l ? wl_container_of(l, a, destroy) : NULL;
}

/* Give the keyboard focus to a surface, and the selection only if the client may see it */
void
keyboardenter(struct wlr_surface *s, const uint32_t *pressed, size_t n,
		const struct wlr_keyboard_modifiers *mods)
{
	struct wlr_data_source *sel = seat->selection_source;
	struct wlr_primary_selection_source *psel = seat->primary_selection_source;
	ClientAccess *a = getaccess(wl_resource_get_client(s->resource));

	if (!a || !(a->input || a->access & AccClipboard)) {
		seat->selection_source = NULL;
		seat->primary_selection_source = NULL;
	}
	wlr_seat_keyboard_notify_enter(seat, s, pressed, n, mods);
	seat->selection_source = sel;
	seat->primary_selection_source = psel;
}

/* The user pressed a key or a button in a surface: the client may see the selection */
void
userinput(struct wlr_surface *s)
{
	struct wlr_data_source *sel = seat->selection_source;
	struct wlr_primary_selection_source *psel = seat->primary_selection_source;
	ClientAccess *a;

	if (!s || !(a = getaccess(wl_resource_get_client(s->resource))) || a->input)
		return;
	a->input = 1;
	if (a->access & AccClipboard || !seat->keyboard_state.focused_client
			|| seat->keyboard_state.focused_client->client
			!= wl_resource_get_client(s->resource))
		return;
	/* Set the same selections again, which sends them to the focused client. A new
	 * focus would send them too, but some clients (menus) exit when they lose it. */
	if (sel) {
		wl_list_remove(&seat->WLR_PRIVATE.selection_source_destroy.link);
		seat->selection_source = NULL;
		wlr_seat_set_selection(seat, sel, seat->selection_serial);
	}
	if (psel) {
		wl_list_remove(&seat->WLR_PRIVATE.primary_selection_source_destroy.link);
		seat->primary_selection_source = NULL;
		wlr_seat_set_primary_selection(seat, psel, seat->primary_selection_serial);
	}
}

/* Change a selection without a message to a focused client that may not see it */
void
setselection(struct wlr_data_source *sel, struct wlr_primary_selection_source *psel,
		int primary, uint32_t serial)
{
	struct wlr_seat_client *focused = seat->keyboard_state.focused_client;
	ClientAccess *a = focused ? getaccess(focused->client) : NULL;

	if (focused && (!a || !(a->input || a->access & AccClipboard)))
		seat->keyboard_state.focused_client = NULL;
	if (primary)
		wlr_seat_set_primary_selection(seat, psel, serial);
	else
		wlr_seat_set_selection(seat, sel, serial);
	seat->keyboard_state.focused_client = focused;
}

bool
globalfilter(const struct wl_client *client, const struct wl_global *global, void *data)
{
	const char *name = wl_global_get_interface(global)->name;
	ClientAccess *a;
	size_t i;

	for (i = 0; i < LENGTH(safeglobals); i++)
		if (!strcmp(name, safeglobals[i]))
			return true;
	for (i = 0; i < LENGTH(privglobals); i++) {
		if (strcmp(name, privglobals[i].name))
			continue;
		return (a = getaccess(client)) && a->access & privglobals[i].access;
	}
	wlr_log(WLR_ERROR, "access: %s is in no list, hidden", name);
	return false;
}

/* Remember the access of a child, which is the leader of a new session */
void
grant(pid_t sid, unsigned int access)
{
	Grant *g = ecalloc(1, sizeof(*g));

	g->sid = sid;
	g->access = access;
	g->next = grants;
	grants = g;
}

/* Collect the processes that exited: the children of dwl, and the orphans of
 * their sessions (dwl is the subreaper). The leader of a session that has other
 * processes stays a zombie. So no new process can get its pid, and with it the
 * access. A process that a scan misses loses the access; it never gets more. */
void
reap(void)
{
	Grant *g, **p;
	DIR *proc;
	struct dirent *e;
	siginfo_t info = {0};
	pid_t pid, sid;

	if (waitid(P_ALL, 0, &info, WEXITED|WNOHANG|WNOWAIT) < 0 || !info.si_pid)
		return;
	for (g = grants; g; g = g->next) {
		info.si_pid = 0;
		waitid(P_PID, (id_t)g->sid, &info, WEXITED|WNOHANG|WNOWAIT);
		g->busy = !info.si_pid;
	}
	if (!(proc = opendir("/proc")))
		return;
	while ((e = readdir(proc))) {
		if ((pid = atoi(e->d_name)) <= 0)
			continue;
		for (g = grants; g && g->sid != pid; g = g->next);
		sid = getsid(pid);
		if (g || waitpid(pid, NULL, WNOHANG) == pid)
			continue;
		for (g = grants; g; g = g->next)
			if (g->sid == sid)
				g->busy = 1;
	}
	closedir(proc);
	for (p = &grants; (g = *p);) {
		if (g->busy) {
			p = &g->next;
			continue;
		}
		waitpid(g->sid, NULL, 0);
		*p = g->next;
		free(g);
	}
}

static int
childexited(int signo, void *data)
{
	reap();
	return 0;
}

/* Stop everything that dwl started */
void
stopchildren(void)
{
	Grant *g;

	for (g = grants; g; g = g->next)
		kill(-g->sid, SIGTERM);
}

void
setupaccess(void)
{
	/* This blocks SIGCHLD, so it must come before the threads of the renderer */
	prctl(PR_SET_CHILD_SUBREAPER, 1);
	wl_event_loop_add_signal(event_loop, SIGCHLD, childexited, NULL);

	wl_display_add_client_created_listener(dpy, &client_created);
	wl_display_set_global_filter(dpy, globalfilter, NULL);
}

void
autostart(void)
{
	size_t i;

	for (i = 0; i < LENGTH(startcmds); i++)
		spawncmd(&startcmds[i], STDERR_FILENO);
}
