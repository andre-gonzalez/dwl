/* Taken from https://github.com/djpohly/dwl/issues/466 */
#define COLOR(hex)    { ((hex >> 24) & 0xFF) / 255.0f, \
                        ((hex >> 16) & 0xFF) / 255.0f, \
                        ((hex >> 8) & 0xFF) / 255.0f, \
                        (hex & 0xFF) / 255.0f }
/* appearance */
static const int sloppyfocus               = 1;  /* focus follows mouse */
static const int bypass_surface_visibility = 0;  /* 1 means idle inhibitors will disable idle tracking even if it's surface isn't visible  */
static const unsigned int borderpx         = 3;  /* border pixel of windows */
static const unsigned int snap             = 32; /* snap pixel */
static const int gappih                    = 0;  /* horiz inner gap between windows */
static const int gappiv                    = 0;  /* vert inner gap between windows */
static const int gappoh                    = 0;  /* horiz outer gap between windows and screen edge */
static const int gappov                    = 0;  /* vert outer gap between windows and screen edge */
/* Ultra-wide mode: when a tag holds exactly one tiled window, keep this many
 * pixels empty on each side instead of letting it span the full width. Enabled
 * automatically at/above ultrawide_minw (see patch/ultrawide.c), and toggled by
 * hand with MOD+Ctrl+Shift+w. */
static const int ultrawide_ov              = 320;  /* side margin for a lone tiled window */
static const int ultrawide_minw            = 2560; /* auto-enable at/above this monitor width */
static const int showbar                   = 1;  /* 0 means no bar */
static const int topbar                    = 1;  /* 0 means bottom bar */
/* X11 makes an icon of a different font as small as the text line. fcft does not,
 * so the icon font has a smaller size here */
static const char *fonts[]                 = {"DejaVu Sans Mono:size=9", "JetBrainsMono Nerd Font:size=7"};
static const double fontdpi                = 103.; /* as Xft.dpi in ~/.Xresources */
static const int fakefullscreen            = 1;  /* 1 means a fullscreen window stays in its tile, and the bar stays visible */
static const float rootcolor[]             = COLOR(0x000000ff);
/* This conforms to the xdg-protocol. Set the alpha to zero to restore the old behavior */
static const float fullscreen_bg[]         = {0.0f, 0.0f, 0.0f, 1.0f}; /* You can also use glsl colors */
/* shadows and blur, see scenefx. The values follow my picom.conf */
static const int shadow_sigma              = 12; /* blur sigma and size of window shadows, 0 disables them */
static const float shadow_color[]          = COLOR(0x00000040);
static const char noshadow[]               = "foot"; /* app_id of windows without a shadow */
/* blur behind translucent windows. Set num_passes to 0 to disable it */
static const struct blur_data blur_data    = { .num_passes = 3, .radius = 3, .noise = 0.0f,
                                               .brightness = 1.0f, .contrast = 1.0f, .saturation = 1.0f };
static const float barbluralpha            = 0.4f;

/* 0x26 is an opacity of 15% */
static uint32_t colors[][4]                = {
	/*                  fg          bg          border      float */
	[SchemeNorm]    = { 0xffffffff, 0x00000026, 0x444444ff, 0xdb8fd9ff },
	[SchemeSel]     = { 0xeeeeeeff, 0x495a9126, 0x495a91ff, 0x495a91ff },
	[SchemeUrg]     = { 0xffffffff, 0x00000026, 0xff0000ff, 0xdb8fd9ff },
	[SchemeTagsSel] = { 0xeeeeeeff, 0x00000026, 0x495a91ff, 0x495a91ff },
	[SchemeTagsOcc] = { 0x8a8888ff, 0x00000026, 0x888888ff, 0x888888ff },
};

/* tagging */
static char *tags[] = { "1", "2", "3", "4", "5", "6", "7", "8", "9" };

/* logging */
static int log_level = WLR_ERROR;

/* An app_id or a title matches when it contains the text of the rule. The last
 * rule that matches sets isfloating. `lswt` shows the app_id and the title. */
static const Rule rules[] = {
	/* app_id                      title                 tags mask  isfloating  monitor  showonrequest */
	{ NULL,                        "pessoal",            1 << 0,    0,          -1,      0 },
	{ "slack",                     NULL,                 1 << 1,    0,          -1,      0 },
	{ NULL,                        "terminal",           1 << 2,    0,          -1,      0 },
	{ "libreoffice",               NULL,                 1 << 2,    0,          -1,      0 },
	{ "zen",                       NULL,                 1 << 3,    0,          -1,      0 },
	{ NULL,                        "web-uberall",        1 << 3,    0,          -1,      0 },
	{ NULL,                        "code",               1 << 4,    0,          -1,      0 },
	{ "virt-manager",              NULL,                 1 << 4,    0,          -1,      0 },
	{ "calibre",                   NULL,                 1 << 4,    0,          -1,      0 },
	{ "draw.io",                   NULL,                 1 << 4,    0,          -1,      0 },
	{ "databricks",                NULL,                 1 << 4,    0,          -1,      0 },
	{ "anki",                      NULL,                 1 << 5,    0,          -1,      0 },
	{ NULL,                        "call",               1 << 5,    0,          -1,      0 },
	{ "DesktopEditors",            NULL,                 1 << 5,    0,          -1,      0 },
	{ "firefox",                   NULL,                 1 << 5,    0,          -1,      0 },
	{ "meet.google.com",           NULL,                 1 << 5,    0,          -1,      0 },
	{ NULL,                        "Google Meet",        1 << 5,    0,          -1,      0 },
	{ NULL,                        "Meet",               1 << 5,    0,          -1,      0 },
	{ "spotify",                   NULL,                 1 << 6,    0,          -1,      0 },
	{ "audiobookshelf",            NULL,                 1 << 6,    0,          -1,      0 },
	{ NULL,                        "WhatsApp",           1 << 7,    0,          -1,      0 },
	{ "DBeaver",                   NULL,                 1 << 7,    0,          -1,      0 },
	{ "codium",                    NULL,                 1 << 7,    0,          -1,      0 },
	{ "com.onepassword.OnePassword", NULL,               1 << 8,    0,          -1,      0 },
	{ "AWS VPN Client",            NULL,                 1 << 8,    0,          -1,      0 },
	/* Only the dashboard; permission popups share the app_id and open on the current tag. */
	{ NULL,                        "OpenSnitch Network Statistics", 1 << 8, 0,  -1,      0 },
	/* The desktop app. An SSH request waits only 60 seconds for an answer, so the
	 * window opens on the current tag, and a request moves it there again. */
	{ "itwarden",                  NULL,                 0,         1,          -1,      1 },
	/* ~/.scripts/neovim-anywhere.sh: scratch nvim buffer, floats centered on the
	 * current tag. Keep last, so a stray title match can't unfloat it. */
	{ "neovim-anywhere",           NULL,                 0,         1,          -1,      0 },
};

/* layout(s) */
static const Layout layouts[] = {
	/* symbol     arrange function */
	{ "",         tile },    /* first entry is default */
	{ "><>",      NULL },    /* no layout function means floating behavior */
	{ "[M]",      monocle },
	{ "|M|",      centeredmaster },
};

/* monitors */
/* (x=-1, y=-1) is reserved as an "autoconfigure" monitor position indicator
 * WARNING: negative values other than (-1, -1) cause problems with Xwayland clients due to
 * https://gitlab.freedesktop.org/xorg/xserver/-/issues/899 */
static const MonitorRule monrules[] = {
   /* name        mfact  nmaster scale layout       rotate/reflect                x    y
    * example of a HiDPI laptop monitor:
    { "eDP-1",    0.5f,  1,      2,    &layouts[0], WL_OUTPUT_TRANSFORM_NORMAL,   -1,  -1 }, */
	{ NULL,       0.75f, 1,      1,    &layouts[0], WL_OUTPUT_TRANSFORM_NORMAL,   -1,  -1 },
	/* default monitor rule: can be changed but cannot be eliminated; at least one monitor rule must exist */
};

/* keyboard */
/* The first keymap is the start keymap. A script selects a keymap by its name,
 * see patch/keymap.c */
static const Keymap keymaps[] = {
	{ "start",  { .layout = "us", .variant = "dvorak-intl", .options = "caps:swapescape" } },
	/* Alt+Space changes between QWERTY and Dvorak */
	{ "dvorak", { .layout = "us,us", .variant = ",dvorak",
	              .options = "caps:swapescape,lv3:rwin_switch,grp:alt_space_toggle" } },
	{ "qwerty", { .layout = "br", .options = "caps:swapescape,kpdl:dot" } },
};

static const int repeat_rate = 50;
static const int repeat_delay = 400;

/* Trackpad */
static const int tap_to_click = 1;
static const int tap_and_drag = 1;
static const int drag_lock = 1;
static const int natural_scrolling = 0;
static const int disable_while_typing = 1;
static const int left_handed = 0;
static const int middle_button_emulation = 0;
/* You can choose between:
LIBINPUT_CONFIG_SCROLL_NO_SCROLL
LIBINPUT_CONFIG_SCROLL_2FG
LIBINPUT_CONFIG_SCROLL_EDGE
LIBINPUT_CONFIG_SCROLL_ON_BUTTON_DOWN
*/
static const enum libinput_config_scroll_method scroll_method = LIBINPUT_CONFIG_SCROLL_2FG;

/* These devices scroll with the ball while the button is down, and not with
 * scroll_method. `libinput list-devices` shows the names. */
static const ScrollRule scrollrules[] = {
	{ "Kensington Expert Wireless TB Mouse", BTN_RIGHT },
};

/* You can choose between:
LIBINPUT_CONFIG_CLICK_METHOD_NONE
LIBINPUT_CONFIG_CLICK_METHOD_BUTTON_AREAS
LIBINPUT_CONFIG_CLICK_METHOD_CLICKFINGER
*/
static const enum libinput_config_click_method click_method = LIBINPUT_CONFIG_CLICK_METHOD_BUTTON_AREAS;

/* You can choose between:
LIBINPUT_CONFIG_SEND_EVENTS_ENABLED
LIBINPUT_CONFIG_SEND_EVENTS_DISABLED
LIBINPUT_CONFIG_SEND_EVENTS_DISABLED_ON_EXTERNAL_MOUSE
*/
static const uint32_t send_events_mode = LIBINPUT_CONFIG_SEND_EVENTS_ENABLED;

/* You can choose between:
LIBINPUT_CONFIG_ACCEL_PROFILE_FLAT
LIBINPUT_CONFIG_ACCEL_PROFILE_ADAPTIVE
*/
static const enum libinput_config_accel_profile accel_profile = LIBINPUT_CONFIG_ACCEL_PROFILE_ADAPTIVE;
static const double accel_speed = 0.0;

/* You can choose between:
LIBINPUT_CONFIG_TAP_MAP_LRM -- 1/2/3 finger tap maps to left/right/middle
LIBINPUT_CONFIG_TAP_MAP_LMR -- 1/2/3 finger tap maps to left/middle/right
*/
static const enum libinput_config_tap_button_map button_map = LIBINPUT_CONFIG_TAP_MAP_LRM;

#define MODKEY WLR_MODIFIER_LOGO
#define ALT    WLR_MODIFIER_ALT
#define CTRL   WLR_MODIFIER_CTRL
#define SHIFT  WLR_MODIFIER_SHIFT

#define TAGKEYS(KEY,TAG) \
	{ MODKEY,                    KEY,            view,            {.ui = 1 << TAG} }, \
	{ MODKEY|CTRL,               KEY,            toggleview,      {.ui = 1 << TAG} }, \
	{ MODKEY|SHIFT,              KEY,            tag,             {.ui = 1 << TAG} }, \
	{ MODKEY|CTRL|SHIFT,         KEY,            toggletag,       {.ui = 1 << TAG} }

/* a hidden bar shows while this key is down */
static const xkb_keysym_t holdkey = XKB_KEY_Super_L;

/* Commands. A normal command (SHCMD) can only use the protocols that are safe for
 * every program. ACCMD gives a command the access that it needs, see the Acc
 * names in dwl.c and patch/access.c. A command with access gives it to all the
 * programs that it starts, except with `setsid program`. */
#define SH(cmd) (const char *const[]){ "/bin/sh", "-c", cmd, NULL }
#define ACCMD(access, cmd) { .v = &(const Cmd){ access, SH(cmd) } }
#define SHCMD(cmd) ACCMD(0, cmd)

/* This program writes the status text to its standard output. A click on a block
 * can open a menu, and the date block copies the date */
static const Cmd statuscmd = { AccMenu|AccClipboard, (const char *const[]){ "dwmblocks", "-0", NULL } };

/* The font and the colors of the bar */
#define DMENU "dmenu_run -fn 'DejaVu Sans Mono:size=9' -nb '#000000' -nf '#ffffff' -sb '#495a91' -sf '#eeeeee'"

#define LOCK "$HOME/.scripts/lock"

/* A program that starts again when it stops. The other programs do not */
#define KEEP(cmd) SH("while :; do " cmd "; sleep 2; done")

/* dwl starts these commands, in this order, and stops them when it exits */
static const Cmd startcmds[] = {
	/* starts graphical-session.target and gives WAYLAND_DISPLAY to systemd and D-Bus */
	{ 0,                      SH("exec wayland-session-start") },
	{ AccMenu,                KEEP("dunst") },
	{ AccMenu,                SH("exec $HOME/.scripts/random-wallpaper.sh") },
	{ AccOutput,              KEEP("kanshi") },
	{ AccOutput,              SH("exec gammastep -l 0:0") },
	{ AccClipboard,           KEEP("wl-paste --watch cliphist store") },
	{ AccIdle|AccLock|AccOutput, KEEP("$HOME/.scripts/idle-lock") },
	{ AccScreen|AccMenu,      KEEP("xdg-desktop-portal-wlr") },
	{ AccInput|AccClipboard,  KEEP("voxtype daemon") },
	{ 0,                      SH("exec opensnitch-ui") },
	{ 0,                      SH("exec lxpolkit") },
	{ 0,                      SH("exec crash-notify") },
	{ 0,                      SH("exec playerctld") },
	{ 0,                      SH("rfkill unblock all") },
	{ AccMenu,                SH("exec $HOME/.scripts/profile-selector") },
};

/* Change a value and show it in the bar for two seconds. SIG is the signal of the block */
#define SHOW(cmd, file, sig) SHCMD(cmd "; touch " file "; ( sleep 2 && rm -f " file " && kill -" sig " $(pidof dwmblocks) ) & kill -" sig " $(pidof dwmblocks)")
#define BACKLIGHT(value) SHOW("brightnessctl set " value, "/tmp/dwm_backlight_show", "45")
#define VOLUME(value)    SHOW("pactl set-sink-volume @DEFAULT_SINK@ " value, "/tmp/dwm_volume_show", "44")
#define MUTE             SHCMD("pactl set-sink-mute @DEFAULT_SINK@ toggle; kill -44 $(pidof dwmblocks)")

static const Key keys[] = {
	/* modifier                  key                  function          argument */
	{ MODKEY,                    XKB_KEY_p,           spawn,            ACCMD(AccMenu, DMENU) },
	{ MODKEY|SHIFT,              XKB_KEY_p,           spawn,            ACCMD(AccAll, "$HOME/.scripts/run-script") },
	{ MODKEY|CTRL,               XKB_KEY_p,           spawn,            ACCMD(AccMenu, "$HOME/.scripts/open-file") },
	{ MODKEY|SHIFT,              XKB_KEY_v,           spawn,            ACCMD(AccMenu|AccClipboard, "$HOME/.scripts/clipboard-menu") },
	{ MODKEY|CTRL,               XKB_KEY_v,           spawn,            ACCMD(AccMenu|AccClipboard, "$HOME/.scripts/copy-to-clipboard.sh") },
	{ MODKEY,                    XKB_KEY_s,           spawn,            ACCMD(AccMenu|AccClipboard, "bw-dmenu") },
	{ MODKEY|SHIFT,              XKB_KEY_s,           spawn,            ACCMD(AccMenu|AccScreen|AccClipboard, "$HOME/.scripts/screenshot") },
	{ MODKEY|CTRL,               XKB_KEY_s,           spawn,            ACCMD(AccMenu|AccScreen|AccClipboard, "$HOME/.scripts/print-to-markdown-note") },
	{ MODKEY|CTRL,               XKB_KEY_k,           spawn,            ACCMD(AccMenu, "$HOME/.scripts/dmenu-kill-processes.sh") },
	{ MODKEY|SHIFT,              XKB_KEY_l,           spawn,            ACCMD(AccLock, LOCK) },
	{ MODKEY|SHIFT,              XKB_KEY_Return,      spawn,            SHCMD("foot tmux new-session \\; set -g status off") },
	{ MODKEY,                    XKB_KEY_w,           spawn,            SHCMD("$HOME/.scripts/web-pessoal") },
	{ MODKEY|SHIFT,              XKB_KEY_w,           spawn,            SHCMD("$HOME/.scripts/web-uberall") },
	{ MODKEY|CTRL,               XKB_KEY_w,           spawn,            ACCMD(AccMenu|AccClipboard, "$HOME/.scripts/add-bookmark") },
	{ MODKEY|SHIFT,              XKB_KEY_n,           spawn,            SHCMD("obsidian") },
	{ MODKEY|SHIFT,              XKB_KEY_d,           spawn,            SHCMD("dunstctl close-all") },
	{ MODKEY,                    XKB_KEY_v,           spawn,            ACCMD(AccClipboard|AccInput, "neovim-anywhere.sh") },
	{ MODKEY,                    XKB_KEY_semicolon,   spawn,            ACCMD(AccClipboard|AccInput, "$HOME/.local/bin/whispering-reply") },
	{ CTRL|SHIFT,                XKB_KEY_semicolon,   spawn,            SHCMD("$HOME/.local/bin/dictate toggle") },
	{ CTRL|SHIFT,                XKB_KEY_q,           spawn,            SHCMD("$HOME/.local/bin/dictate cancel") },
	{ CTRL|SHIFT,                XKB_KEY_x,           spawn,            ACCMD(AccMenu, "$HOME/.local/bin/dictate prompt") },
	{ MODKEY,                    XKB_KEY_F2,          spawn,            BACKLIGHT("5%-") },
	{ MODKEY,                    XKB_KEY_F3,          spawn,            BACKLIGHT("+5%") },
	{ MODKEY|SHIFT,              XKB_KEY_F2,          spawn,            BACKLIGHT("1%-") },
	{ MODKEY|SHIFT,              XKB_KEY_F3,          spawn,            BACKLIGHT("+1%") },
	{ MODKEY,                    XKB_KEY_F6,          spawn,            MUTE },
	{ MODKEY,                    XKB_KEY_F7,          spawn,            VOLUME("-1000") },
	{ MODKEY,                    XKB_KEY_F8,          spawn,            VOLUME("+1000") },
	{ MODKEY|SHIFT,              XKB_KEY_F7,          spawn,            VOLUME("-625") },
	{ MODKEY|SHIFT,              XKB_KEY_F8,          spawn,            VOLUME("+625") },
	{ 0,                         XKB_KEY_XF86AudioMute,        spawn,   MUTE },
	{ 0,                         XKB_KEY_XF86AudioLowerVolume, spawn,   VOLUME("-1000") },
	{ 0,                         XKB_KEY_XF86AudioRaiseVolume, spawn,   VOLUME("+1000") },
	{ 0,                         XKB_KEY_XF86AudioPlay,        spawn,   SHCMD("playerctl -p playerctld play-pause") },
	{ 0,                         XKB_KEY_XF86AudioPause,       spawn,   SHCMD("playerctl -p playerctld play-pause") },
	{ 0,                         XKB_KEY_XF86AudioNext,        spawn,   SHCMD("playerctl -p playerctld next") },
	{ 0,                         XKB_KEY_XF86AudioPrev,        spawn,   SHCMD("playerctl -p playerctld previous") },
	{ MODKEY|SHIFT,              XKB_KEY_b,           spawn,            SHCMD("$HOME/.scripts/conectar-nothing-ear-a") },
	{ MODKEY,                    XKB_KEY_F1,          spawn,            SHCMD("playerctl play-pause") },
	{ CTRL|SHIFT,                XKB_KEY_Escape,      spawn,            SHCMD("foot btop") },
	{ MODKEY|SHIFT,              XKB_KEY_a,           spawn,            SHCMD("pavucontrol") },
	{ MODKEY|CTRL,               XKB_KEY_a,           spawn,            SHCMD("switch-audio-output") },
	{ MODKEY,                    XKB_KEY_o,           spawn,            ACCMD(AccMenu, "$HOME/.scripts/web") },
	{ MODKEY|CTRL,               XKB_KEY_o,           spawn,            ACCMD(AccMenu, "$HOME/.scripts/web -b") },
	{ MODKEY,                    XKB_KEY_a,           spawn,            ACCMD(AccMenu, "$HOME/.scripts/todo") },
	{ MODKEY,                    XKB_KEY_c,           spawn,            ACCMD(AccMenu|AccClipboard, "chatgpt-dmenu") },
	{ MODKEY,                    XKB_KEY_r,           spawn,            ACCMD(AccClipboard, "$HOME/.scripts/read-it-later") },
	{ MODKEY|SHIFT,              XKB_KEY_r,           spawn,            ACCMD(AccClipboard, "$HOME/.scripts/watch-it-later") },
	{ MODKEY,                    XKB_KEY_e,           spawn,            SHCMD("enteauth") },
	{ MODKEY,                    XKB_KEY_b,           togglebar,        {0} },
	{ MODKEY,                    XKB_KEY_j,           focusstack,       {.i = +1} },
	{ MODKEY,                    XKB_KEY_k,           focusstack,       {.i = -1} },
	{ MODKEY,                    XKB_KEY_i,           incnmaster,       {.i = +1} },
	{ MODKEY,                    XKB_KEY_d,           incnmaster,       {.i = -1} },
	{ MODKEY,                    XKB_KEY_h,           setmfact,         {.f = -0.05f} },
	{ MODKEY,                    XKB_KEY_l,           setmfact,         {.f = +0.05f} },
	{ MODKEY|SHIFT,              XKB_KEY_j,           movestack,        {.i = +1} },
	{ MODKEY|SHIFT,              XKB_KEY_k,           movestack,        {.i = -1} },
	{ MODKEY,                    XKB_KEY_Return,      zoom,             {0} },
	{ MODKEY|ALT,                XKB_KEY_u,           incrgaps,         {.i = +1} },
	{ MODKEY|ALT|SHIFT,          XKB_KEY_u,           incrgaps,         {.i = -1} },
	{ MODKEY|ALT,                XKB_KEY_i,           incrigaps,        {.i = +1} },
	{ MODKEY|ALT|SHIFT,          XKB_KEY_i,           incrigaps,        {.i = -1} },
	{ MODKEY|ALT,                XKB_KEY_o,           incrogaps,        {.i = +1} },
	{ MODKEY|ALT|SHIFT,          XKB_KEY_o,           incrogaps,        {.i = -1} },
	{ MODKEY|ALT,                XKB_KEY_6,           incrihgaps,       {.i = +1} },
	{ MODKEY|ALT|SHIFT,          XKB_KEY_6,           incrihgaps,       {.i = -1} },
	{ MODKEY|ALT,                XKB_KEY_7,           incrivgaps,       {.i = +1} },
	{ MODKEY|ALT|SHIFT,          XKB_KEY_7,           incrivgaps,       {.i = -1} },
	{ MODKEY|ALT,                XKB_KEY_8,           incrohgaps,       {.i = +1} },
	{ MODKEY|ALT|SHIFT,          XKB_KEY_8,           incrohgaps,       {.i = -1} },
	{ MODKEY|ALT,                XKB_KEY_9,           incrovgaps,       {.i = +1} },
	{ MODKEY|ALT|SHIFT,          XKB_KEY_9,           incrovgaps,       {.i = -1} },
	{ MODKEY|ALT,                XKB_KEY_0,           togglegaps,       {0} },
	{ MODKEY|ALT|SHIFT,          XKB_KEY_0,           defaultgaps,      {0} },
	{ MODKEY|CTRL|SHIFT,         XKB_KEY_w,           toggleultrawide,  {0} },
	{ MODKEY,                    XKB_KEY_Tab,         view,             {0} },
	{ MODKEY|SHIFT,              XKB_KEY_c,           killclient,       {0} },
	{ MODKEY|SHIFT,              XKB_KEY_q,           quit,             {0} },
	{ MODKEY,                    XKB_KEY_t,           setlayout,        {.v = &layouts[0]} },
	{ MODKEY,                    XKB_KEY_f,           setlayout,        {.v = &layouts[1]} },
	{ MODKEY,                    XKB_KEY_m,           setlayout,        {.v = &layouts[2]} },
	{ MODKEY,                    XKB_KEY_u,           setlayout,        {.v = &layouts[3]} },
	{ MODKEY,                    XKB_KEY_space,       setlayout,        {0} },
	{ MODKEY|SHIFT,              XKB_KEY_space,       togglefloating,   {0} },
	{ MODKEY,                    XKB_KEY_y,           togglefullscreen, {0} },
	{ MODKEY,                    XKB_KEY_0,           view,             {.ui = ~0} },
	{ MODKEY|SHIFT,              XKB_KEY_0,           tag,              {.ui = ~0} },
	{ MODKEY,                    XKB_KEY_comma,       focusmon,         {.i = WLR_DIRECTION_LEFT} },
	{ MODKEY,                    XKB_KEY_period,      focusmon,         {.i = WLR_DIRECTION_RIGHT} },
	{ MODKEY|SHIFT,              XKB_KEY_comma,       tagmon,           {.i = WLR_DIRECTION_LEFT} },
	{ MODKEY|SHIFT,              XKB_KEY_period,      tagmon,           {.i = WLR_DIRECTION_RIGHT} },
	{ MODKEY|CTRL|SHIFT,         XKB_KEY_comma,       tagallmon,        {.i = WLR_DIRECTION_LEFT} },
	{ MODKEY|CTRL|SHIFT,         XKB_KEY_period,      tagallmon,        {.i = WLR_DIRECTION_RIGHT} },
	TAGKEYS(                     XKB_KEY_1,           0),
	TAGKEYS(                     XKB_KEY_2,           1),
	TAGKEYS(                     XKB_KEY_3,           2),
	TAGKEYS(                     XKB_KEY_4,           3),
	TAGKEYS(                     XKB_KEY_5,           4),
	TAGKEYS(                     XKB_KEY_6,           5),
	TAGKEYS(                     XKB_KEY_7,           6),
	TAGKEYS(                     XKB_KEY_8,           7),
	TAGKEYS(                     XKB_KEY_9,           8),

	/* Ctrl-Alt-Fx is used to switch to another VT, if you don't know what a VT is
	 * do not remove them.
	 */
#define CHVT(n) { WLR_MODIFIER_CTRL|WLR_MODIFIER_ALT,XKB_KEY_F##n, chvt, {.ui = (n)} }
	CHVT(1), CHVT(2), CHVT(3), CHVT(4), CHVT(5), CHVT(6),
	CHVT(7), CHVT(8), CHVT(9), CHVT(10), CHVT(11), CHVT(12),
};

static const Button buttons[] = {
	{ ClkLtSymbol, 0,      BTN_LEFT,   setlayout,      {0} },
	{ ClkLtSymbol, 0,      BTN_RIGHT,  setlayout,      {.v = &layouts[2]} },
	{ ClkStatus,   0,      BTN_LEFT,   sigstatusbar,   {.i = 1} },
	{ ClkStatus,   0,      BTN_MIDDLE, sigstatusbar,   {.i = 2} },
	{ ClkStatus,   0,      BTN_RIGHT,  sigstatusbar,   {.i = 3} },
	{ ClkClient,   MODKEY, BTN_LEFT,   moveresize,     {.ui = CurMove} },
	{ ClkClient,   MODKEY, BTN_MIDDLE, togglefloating, {0} },
	{ ClkClient,   MODKEY, BTN_RIGHT,  moveresize,     {.ui = CurResize} },
	{ ClkTagBar,   0,      BTN_LEFT,   view,           {0} },
	{ ClkTagBar,   0,      BTN_RIGHT,  toggleview,     {0} },
	{ ClkTagBar,   MODKEY, BTN_LEFT,   tag,            {0} },
	{ ClkTagBar,   MODKEY, BTN_RIGHT,  toggletag,      {0} },
};

static const Axis axes[] = {
	{ 0 }, /* no scroll bindings */
};
