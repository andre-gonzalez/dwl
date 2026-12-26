# dwl - my dwm for Wayland

This is my build of [dwl](https://codeberg.org/dwl/dwl) 0.9. It has the features, the keys and the looks of [my dwm](https://github.com/andre-gonzalez/dwm), and an access check that X11 cannot have. All settings are in `config.h`. The README of dwl follows [below](#dwl---dwm-for-wayland).

## Features

- The dwm bar with a transparent background, blur, and the same status blocks: [dwmblocks-async](https://github.com/andre-gonzalez/dwmblocks-async) writes the text to its standard output (`dwmblocks -0`), and a click on a block runs its command.
- Hold `Super` to see a hidden bar.
- Tile, float, monocle and centered master layouts, and gaps with keys.
- Ultra-wide mode: one lone window does not span the full width of the screen (`patch/ultrawide.c`).
- Window blur and shadows, from [scenefx](https://github.com/wlrfx/scenefx).
- `tagallmon`: move all windows to a different monitor.
- Fake fullscreen: a program that asks for fullscreen shows its fullscreen view in its tile, and the bar stays visible. Hide the bar with `Super+b`, or set `fakefullscreen` to 0 for the normal behavior.
- Keymaps: `config.h` has a list of keymaps, and a script selects one by its name (`patch/keymap.c`). The name `capslock` changes the state of Caps Lock.

  ```sh
  echo qwerty > "$XDG_RUNTIME_DIR/$WAYLAND_DISPLAY.keymap"
  ```
- `showonrequest`: a window with this rule (Bitwarden) comes to the current tag when it asks for attention. It does not get the keyboard, so a key that you press at this moment does not answer its question.
- A start list. dwl starts the programs, starts some of them again when they stop, and stops all of them when it exits.
- No XWayland. All X11 programs on one X server can read each other, so each X11 program gets its own server (`x11-run`, in my NixOS configuration).

## Access check

In X11, each program can read the keyboard, the screen and the clipboard of all others. Wayland does not permit that, but most compositors give the same power back through extra protocols: any program can take a screenshot with `grim`, type with `wtype`, or read the clipboard with `wl-paste`.

This dwl shows a program only the protocols that are safe for every program. The others are in classes, and a program gets a class only when `config.h` says so:

| Class | What it permits |
|---|---|
| `AccMenu` | Draw over all windows and take the keyboard (menus, notifications, wallpaper) |
| `AccScreen` | Read the screen |
| `AccClipboard` | Read and set the clipboard at any time |
| `AccInput` | Type, click, and act as an input method |
| `AccLock` | Lock the session |
| `AccOutput` | Change the screens: layout, power, colors |
| `AccIdle` | See when the user is idle |
| `AccAll` | All of the above |

```c
/* the start list */
{ AccScreen|AccMenu, KEEP("xdg-desktop-portal-wlr") },
/* a key */
{ MODKEY|SHIFT, XKB_KEY_s, spawn, ACCMD(AccMenu|AccScreen|AccClipboard, "$HOME/.scripts/screenshot") },
```

How it works (`patch/access.c`):

- dwl starts each command in a new session (`setsid`) and records the session ID. A client gets the access of its session. dwl finds the session through a file descriptor of the client process (`SO_PEERPIDFD`), so a new process cannot take the number of an old one.
- **The children of a command have the same access.** A script that starts a normal program must start it with `setsid program`.
- A protocol that is not in the list is hidden. A new protocol of a later wlroots version stays hidden until somebody adds it.
- The clipboard is part of the core protocol, and a program gets it when its window has the focus. Here it gets it only after a key press or a click in the window. A program that opens a window for a moment cannot read the clipboard.

Consequences:

- `grim`, `slurp`, `wtype`, `wl-paste` and menus do not work from a terminal. Start them with a key, or with the script menu (`Super+Shift+p`).
- A program in the terminal can copy with OSC 52, but it cannot read the clipboard. Paste with `Ctrl+Shift+V`.

Limits:

- The check stops a program that uses Wayland. It does not stop a program that changes your files: such a program can change `~/.scripts/screenshot` or the shell configuration, and wait. Only a sandbox stops that.
- When a program asks for the screen through the portal, a menu asks you which screen to share.
- All programs of the user can select a keymap of `config.h`. They cannot load a different one.

## Build

The dependencies are those of dwl, and fcft, tllist, libdrm and [scenefx](https://github.com/wlrfx/scenefx) 0.5. With Nix, the package is `pkgs/dwl.nix` in my NixOS configuration.

```sh
make
sudo make install
```

---

# dwl - dwm for Wayland

Join us on our [Discord server]  
Or Matrix: [#dwl-official:matrix.org]  
Or on our IRC channel: [#dwl on Libera Chat]

dwl is a compact, hackable compositor for [Wayland] based on [wlroots]. It is
intended to fill the same space in the Wayland world that [dwm] does in X11,
primarily in terms of functionality, and secondarily in terms of
philosophy. Like [dwm], dwl is:

- Easy to understand, hack on, and extend with patches
- One C source file configurable via `config.h`
- Tied to as few external dependencies as possible

## Getting Started:

### Latest semi-stable [release]
This is probably where you want to start. This builds against the [wlroots]
versions currently shipping in major distributions. If your
distribution's `wlroots` version is older, use an earlier dwl [release].
The `wlroots` version against which a given `dwl` release builds is specified
with each release on the [release] page

### Development branch [main]
Active development progresses on the `main` branch. The `main` branch is built
against the latest release of [wlroots]. PRs should target this branch unless they
depend on functionality that is not in the current release of `wlroots`.

### Preview branch [wlroots-next]
The `wlroots-next` branch is built against the git version of [wlroots], which
is unstable and changes frequently. PRs requiring functionality from the git
version of `wlroots` should target this branch.

### Building dwl
dwl has the following dependencies:
- libinput
- wayland
- wlroots (compiled with the libinput backend)
- xkbcommon
- wayland-protocols (compile-time only)
- pkg-config (compile-time only)

dwl has the following additional dependencies if XWayland support is enabled:
- libxcb
- libxcb-wm
- wlroots (compiled with X11 support)
- Xwayland (runtime only)

Install these (and their `-devel` versions if your distro has separate
development packages) and run `make`. If you wish to build against a released
version of wlroots (*you probably do*), use a [release] or a [0.x branch]. If
you want to use the unstable development `main` branch, you need to use the git
version of [wlroots].

To enable XWayland, you should uncomment its flags in `config.mk`.

## Configuration

All configuration is done by editing `config.h` and recompiling, in the same
manner as [dwm]. There is no way to separately restart the window manager in
Wayland without restarting the entire display server, so any changes will take
effect the next time dwl is executed.

As in the [dwm] community, we encourage users to share patches they have
created. Check out the [dwl-patches] repository!

## Running dwl

dwl can be run on any of the backends supported by wlroots. This means you can
run it as a separate window inside either an X11 or Wayland session, as well as
directly from a VT console. Depending on your distro's setup, you may need to
add your user to the `video` and `input` groups before you can run dwl on a
VT. If you are using `elogind` or `systemd-logind` you need to install polkit;
otherwise you need to add yourself in the `seat` group and enable/start the
seatd daemon.

When dwl is run with no arguments, it will launch the server and begin handling
any shortcuts configured in `config.h`. There is no status bar or other
decoration initially; these are instead clients that can be run within the
Wayland session. Do note that the default background color is grey. This can be
modified in `config.h`.

If you would like to run a script or command automatically at startup, you can
specify the command using the `-s` option. This command will be executed as a
shell command using `/bin/sh -c`.  It serves a similar function to `.xinitrc`,
but differs in that the display server will not shut down when this process
terminates. Instead, dwl will send this process a SIGTERM at shutdown and wait
for it to terminate (if it hasn't already). This makes it ideal for execing into
a user service manager like [s6], [anopa], [runit], [dinit], or [`systemd
--user`].

Note: The `-s` command is run as a *child process* of dwl, which means that it
does not have the ability to affect the environment of dwl or of any processes
that it spawns. If you need to set environment variables that affect the entire
dwl session, these must be set prior to running dwl. For example, Wayland
requires a valid `XDG_RUNTIME_DIR`, which is usually set up by a session manager
such as `elogind` or `systemd-logind`.  If your system doesn't do this
automatically, you will need to configure it prior to launching `dwl`, e.g.:

    export XDG_RUNTIME_DIR=/tmp/xdg-runtime-$(id -u)
    mkdir -p $XDG_RUNTIME_DIR
    dwl

### Status information

Information about selected layouts, current window title, app-id, and
selected/occupied/urgent tags is written to the stdin of the `-s` command (see
the `STATUS INFORMATION` section in `_dwl_(1)`).  This information can be used to
populate an external status bar with a script that parses the
information. Failing to read this information will cause dwl to block, so if you
do want to run a startup command that does not consume the status information,
you can close standard input with the `<&-` shell redirection, for example:

    dwl -s 'foot --server <&-'

If your startup command is a shell script, you can achieve the same inside the
script with the line

    exec <&-

To get a list of status bars that work with dwl consult our [wiki].

### (Known) Java nonreparenting WM issue
Certain IDEs don't display correctly unless an environmental variable for Java AWT
indicates that the WM is nonreparenting.

For some Java AWT-based IDEs, such as Xilinx Vivado and Microchip MPLAB X, the
following environment variable needs to be set before running the IDE or dwl:

    export _JAVA_AWT_WM_NONREPARENTING=1

## Replacements for X applications

You can find a [list of useful resources on our wiki].

## Background

dwl is not meant to provide every feature under the sun. Instead, like [dwm], it
sticks to features which are necessary, simple, and straightforward to implement
given the base on which it is built. Implemented default features are:

- Any features provided by [dwm]/Xlib: simple window borders, tags, keybindings,
  client rules, mouse move/resize. Providing a built-in status bar is an
  exception to this goal, to avoid dependencies on font rendering and/or drawing
  libraries when an external bar could work well.
- Configurable multi-monitor layout support, including position and rotation
- Configurable HiDPI/multi-DPI support
- Idle-inhibit protocol which lets applications such as mpv disable idle
  monitoring
- Provide information to external status bars via stdout/stdin
- Urgency hints via xdg-activate protocol
- Support screen lockers via ext-session-lock-v1 protocol
- Various Wayland protocols
- XWayland support as provided by wlroots (can be enabled in `config.mk`)
- Layer shell popups (used by Waybar)
- Damage tracking provided by scenegraph API

Given the Wayland architecture, dwl has to implement features from [dwm] **and**
the xorg-server. Because of this, it is impossible to maintain the original
project goal of 2000 SLOC and have a reasonably complete compositor with
features comparable to [dwm]. However, this does not mean that the code will grow
indiscriminately. We will try to keep the code as small as possible.

Features under consideration (possibly as patches) are:

- Protocols made trivial by wlroots

Feature *non-goals* for the main codebase include:

- Client-side decoration (any more than is necessary to tell the clients not to)
- Client-initiated window management, such as move, resize, and close, which can
  be done through the compositor
- Animations and visual effects

## Acknowledgements

dwl began by extending the TinyWL example provided (CC0) by the sway/wlroots
developers. This was made possible in many cases by looking at how sway
accomplished something, then trying to do the same in as suckless a way as
possible.

Many thanks to suckless.org and the [dwm] developers and community for the
inspiration, and to the various contributors to the project, including:

- **Devin J. Pohly for creating and nurturing the fledgling project**
- Alexander Courtis for the XWayland implementation
- Guido Cella for the layer-shell protocol implementation, patch maintenance,
  and for helping to keep the project running
- Stivvo for output management and fullscreen support, and patch maintenance

Also, thanks to our current lead developers:

- @thanatos
- @guidocella

[wlroots]: https://gitlab.freedesktop.org/wlroots
[dwm]: https://dwm.suckless.org/
[`systemd --user`]: https://wiki.archlinux.org/title/Systemd/User
[#dwl on Libera Chat]: https://web.libera.chat/?channels=#dwl
[0.7-rc1]: https://codeberg.org/dwl/dwl/releases/tag/v0.7-rc1
[0.x branch]: https://codeberg.org/dwl/dwl/branches
[anopa]: https://jjacky.com/anopa/
[dinit]: https://davmac.org/projects/dinit/
[dwl-patches]: https://codeberg.org/dwl/dwl-patches
[list of useful resources on our wiki]: https://codeberg.org/dwl/dwl/wiki/Home#migrating-from-x
[main]: https://codeberg.org/dwl/dwl/src/branch/main
[wlroots-next]: https://codeberg.org/dwl/dwl/src/branch/wlroots-next
[release]: https://codeberg.org/dwl/dwl/releases
[runit]: http://smarden.org/runit/faq.html#userservices
[s6]: https://skarnet.org/software/s6/
[wlroots]: https://gitlab.freedesktop.org/wlroots/wlroots/
[wiki]: https://codeberg.org/dwl/dwl/wiki/Home#compatible-status-bars
[Discord server]: https://discord.gg/jJxZnrGPWN
[Wayland]: https://wayland.freedesktop.org/
[#dwl-official:matrix.org]: https://matrix.to/#/#dwl-official:matrix.org
