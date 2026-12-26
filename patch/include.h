/* Own additions to dwl, ported from my dwm build. */
static void autostart(void);
static void centeredmaster(Monitor *m);
static void clientcreated(struct wl_listener *listener, void *data);
static void clientdestroyed(struct wl_listener *listener, void *data);
static struct xkb_keymap *createkeymap(const struct xkb_rule_names *names);
static void defaultgaps(const Arg *arg);
static uint32_t bordercolor(Client *c, int scheme);
static unsigned int borderwidth(Client *c);
static void getgaps(Monitor *m, int *oh, int *ov, int *ih, int *iv, int *n);
static bool globalfilter(const struct wl_client *client, const struct wl_global *global,
		void *data);
static void grant(pid_t sid, unsigned int access);
static void holdbar(int hold);
static void keyboardenter(struct wlr_surface *s, const uint32_t *pressed, size_t n,
		const struct wlr_keyboard_modifiers *mods);
static void incrgaps(const Arg *arg);
static void incrigaps(const Arg *arg);
static void incrihgaps(const Arg *arg);
static void incrivgaps(const Arg *arg);
static void incrogaps(const Arg *arg);
static void incrohgaps(const Arg *arg);
static void incrovgaps(const Arg *arg);
static void reap(void);
static void setgaps(int oh, int ov, int ih, int iv);
static void setselection(struct wlr_data_source *sel, struct wlr_primary_selection_source *psel,
		int primary, uint32_t serial);
static void setsmartov(Monitor *m);
static void setupaccess(void);
static void sigstatusbar(const Arg *arg);
static void startkeymap(void);
static void startstatus(void);
static void stopchildren(void);
static void stopkeymap(void);
static int statusin(int fd, unsigned int mask, void *data);
static int statussigat(Monitor *m, int x);
static void tagallmon(const Arg *arg);
static void showonrequest(Client *c);
static void togglegaps(const Arg *arg);
static void toggleultrawide(const Arg *arg);
static void userinput(struct wlr_surface *s);
