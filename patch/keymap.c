/* Select a keymap of config.h, or press Caps Lock, at run time.
 *
 * Wayland has no setxkbmap: only the compositor has the keymap. dwl reads the
 * name of a keymap from a pipe:
 *
 *   echo qwerty > "$XDG_RUNTIME_DIR/$WAYLAND_DISPLAY.keymap"
 *
 * The name "capslock" locks or unlocks Caps Lock. Another name does nothing, so
 * a program cannot load a keymap that is not in config.h. */
static char keymappath[108];

struct xkb_keymap *
createkeymap(const struct xkb_rule_names *names)
{
	struct xkb_context *context = xkb_context_new(XKB_CONTEXT_NO_FLAGS);
	struct xkb_keymap *keymap = xkb_keymap_new_from_names(context, names,
			XKB_KEYMAP_COMPILE_NO_FLAGS);

	xkb_context_unref(context);
	return keymap;
}

/* Give a keymap and the locked modifiers to all keyboards.
 *
 * wlroots copies a change of one keyboard to the other keyboards of the group,
 * but it does not copy a change of the group itself. Without this copy the next
 * key press of a keyboard would bring its old state back. So a keyboard without
 * keys joins the group for a moment, and gets the change. */
static void
updatekeyboards(struct xkb_keymap *keymap, uint32_t lockedmods)
{
	static const struct wlr_keyboard_impl impl = { .name = "dwl-keymap" };
	struct wlr_keyboard_group *group = kb_group->wlr_group;
	struct wlr_keyboard_modifiers mods = group->keyboard.modifiers;
	struct wlr_keyboard kb = {0};

	wlr_keyboard_init(&kb, &impl, impl.name);
	wlr_keyboard_set_keymap(&kb, group->keyboard.keymap);
	wlr_keyboard_group_add_keyboard(group, &kb);

	if (keymap) {
		wlr_keyboard_set_keymap(&kb, keymap);
		mods.group = 0; /* start with the first layout of the keymap */
	}
	/* wlroots copies only a change, so kb must have the old state first */
	wlr_keyboard_notify_modifiers(&kb, mods.depressed, mods.latched, mods.locked, mods.group);
	wlr_keyboard_notify_modifiers(&kb, mods.depressed, mods.latched, lockedmods, mods.group);

	wlr_keyboard_group_remove_keyboard(group, &kb);
	wlr_keyboard_finish(&kb);

	/* A new keymap changes the modifiers without an event */
	wlr_seat_set_keyboard(seat, &group->keyboard);
	wlr_seat_keyboard_notify_modifiers(seat, &group->keyboard.modifiers);
}

static void
setkeymap(const char *name)
{
	uint32_t mods = kb_group->wlr_group->keyboard.modifiers.locked;
	struct xkb_keymap *keymap;
	size_t i;

	if (!strcmp(name, "capslock")) {
		updatekeyboards(NULL, mods ^ WLR_MODIFIER_CAPS);
		return;
	}
	for (i = 0; i < LENGTH(keymaps); i++) {
		if (strcmp(name, keymaps[i].name) || !(keymap = createkeymap(&keymaps[i].rules)))
			continue;
		updatekeyboards(keymap, mods);
		xkb_keymap_unref(keymap);
		return;
	}
}

static int
keymapin(int fd, unsigned int mask, void *data)
{
	char buf[256], *name, *next = buf;
	ssize_t n = read(fd, buf, sizeof(buf) - 1);

	if (n <= 0)
		return 0;
	buf[n] = '\0';
	while ((name = strsep(&next, "\n")))
		setkeymap(name);
	return 0;
}

void
startkeymap(void)
{
	int fd;

	snprintf(keymappath, sizeof(keymappath), "%s/%s.keymap",
			getenv("XDG_RUNTIME_DIR"), getenv("WAYLAND_DISPLAY"));
	unlink(keymappath); /* from a dwl that crashed */
	/* Open it for writing too, so that it stays open when a writer exits */
	if (mkfifo(keymappath, 0600) < 0
			|| (fd = open(keymappath, O_RDWR|O_NONBLOCK|O_CLOEXEC)) < 0) {
		wlr_log_errno(WLR_ERROR, "cannot create %s", keymappath);
		return;
	}
	wl_event_loop_add_fd(event_loop, fd, WL_EVENT_READABLE, keymapin, NULL);
}

void
stopkeymap(void)
{
	unlink(keymappath);
}
