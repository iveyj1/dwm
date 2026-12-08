/* See LICENSE file for copyright and license details. */

/* appearance */
static const unsigned int borderpx  = 1;        /* border pixel of windows */
static const unsigned int snap      = 32;       /* snap pixel */
static const int swallowfloating    = 1;        /* 1 means swallow floating windows */
static const int showbar            = 1;        /* 0 means no bar */
static const int topbar             = 1;        /* 0 means bottom bar */
/* Fallback only; dwm-session supplies dwm.font from Xresources via -fn. */
static const char *fonts[]          = { "monospace:size=11" };
static const char col_gray1[]       = "#222222";
static const char col_gray2[]       = "#444444";
static const char col_gray3[]       = "#bbbbbb";
static const char col_gray4[]       = "#eeeeee";
static const char col_cyan[]        = "#005577";
static const char *colors[][3]      = {
	/*               fg         bg         border   */
	[SchemeNorm] = { col_gray3, col_gray1, col_gray2 },
	[SchemeSel]  = { col_gray4, col_cyan,  col_cyan  },
};

/* tagging */
#define MAX_TAGLEN 16
static char tags[][MAX_TAGLEN] = { "1", "2", "3", "4", "5", "6", "7", "8", "9" };

static const Rule rules[] = {
	/* xprop(1):
	 *	WM_CLASS(STRING) = instance, class
	 *	WM_NAME(STRING) = title
	 */
	/* class                     instance title          tags mask  isfloating  isterminal  noswallow  monitor */
	{ "Gimp",                    NULL,    NULL,          0,         1,          0,           0,        -1 },
	{ "St",                      NULL,    NULL,          0,         0,          1,           0,        -1 },
	{ "StHelp",                  "st-help", NULL,        0,         1,          0,           1,        -1 },
	{ "Swallow",                 NULL,    NULL,          0,         0,          1,           0,        -1 },
	{ "NoSwallow",               NULL,    NULL,          0,         0,          1,           1,        -1 },
	{ "st-256color",             NULL,    NULL,          0,         0,          1,           0,        -1 },
	{ "kitty",                   NULL,    NULL,          0,         0,          1,           0,        -1 },
	{ "com.mitchellh.ghostty",   NULL,    NULL,          0,         0,          1,           0,        -1 },
	{ NULL,                      NULL,    "Event Tester",0,         0,          0,           1,        -1 }, /* xev */
};

/* layout(s) */
static const float mfact     = 0.50; /* factor of master area size [0.05..0.95] */
static const int nmaster     = 1;    /* number of clients in master area */
static const int resizehints = 1;    /* 1 means respect size hints in tiled resizals */
static const int lockfullscreen = 1; /* 1 will force focus on the fullscreen window */
static const int refreshrate = 120;  /* refresh rate (per second) for client move/resize */

static const Layout layouts[] = {
	/* symbol     arrange function */
	{ "[]=",      tile },    /* first entry is default */
	{ "><>",      NULL },    /* no layout function means floating behavior */
	{ "[M]",      monocle },
};

/* key definitions */
#include <X11/XF86keysym.h>
#define MODKEY Mod4Mask
#define TAGKEYS(KEY,TAG) \
	{ MODKEY,                       KEY,      view,           {.ui = 1 << TAG} }, \
	{ MODKEY|ShiftMask,             KEY,      tagandview,     {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask,           KEY,      toggleview,     {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask|ShiftMask, KEY,      toggletag,      {.ui = 1 << TAG} },

/* helper for spawning shell commands in the pre dwm-5.0 fashion */
#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }

/* commands */
static char dmenumon[2] = "0"; /* component of dmenucmd, manipulated in spawn() */
static const char *dmenucmd[] = { "dmenu_run", "-m", dmenumon, "-nb", col_gray1, "-nf", col_gray3, "-sb", col_cyan, "-sf", col_gray4, NULL };
static const char *termcmd[]  = { "sh", "-c" ,"cd $HOME;exec st", NULL };
static const char *term1cmd[]  = { "sh", "-c" ,"cd $HOME;exec kitty", NULL };
static const char *term2cmd[]  = { "sh", "-c" ,"cd $HOME;exec ghostty", NULL };
static const char *keymapcmd[] = { "/bin/sh", "-c", "dwm-keymap", NULL };
static const char *sthelpcmd[] = { "/bin/sh", "-c", "dwm-st-help", NULL };
static const char *fmcmd[] = { "sh", "-c", "cd \"$HOME\" && 'dwm-fmgr'", NULL };
static const char *termfmcmd[] = { "sh", "-c", "cd \"$HOME\" && 'dwm-term-fmgr'", NULL };
static const char *floatcmd[] = { "sh", "-c" ,"cd $HOME;exec st", NULL };
/* Negative x/y are offsets from the right/bottom edge of the selected monitor.
 * Set centered to 1 to ignore x/y and center on the selected monitor. */
static const FloatingWindow floatwin = { floatcmd, -1000, 20, 800, 500, 1 };
static const char *browsercmd[]  = { "sh", "-c", "command -v brave-browser >/dev/null 2>&1 && exec brave-browser || command -v brave >/dev/null 2>&1 && exec brave || exec flatpak run com.brave.Browser", NULL };
#define VOLUP "wpctl set-volume -l 1.0 @DEFAULT_AUDIO_SINK@ 5%+; pkill -RTMIN+10 dwmblocks"
#define VOLDOWN "wpctl set-volume @DEFAULT_AUDIO_SINK@ 5%-; pkill -RTMIN+10 dwmblocks"
#define VOLMUTE "wpctl set-mute @DEFAULT_AUDIO_SINK@ toggle; pkill -RTMIN+10 dwmblocks"
#define MICMUTE "wpctl set-mute @DEFAULT_AUDIO_SOURCE@ toggle; pkill -RTMIN+10 dwmblocks"
static const char *playpausecmd[] = { "playerctl", "play-pause", NULL };
static const char *nextcmd[]      = { "playerctl", "next", NULL };
static const char *prevcmd[]      = { "playerctl", "previous", NULL };
static const char *stopcmd[]      = { "playerctl", "stop", NULL };
static const char *brightupcmd[]  = { "dwm-brightness", "up", NULL };
static const char *brightdowncmd[] = { "dwm-brightness", "down", NULL };
static const char *screenshotcmd[] = { "sh", "-c", "cd $HOME;dwm-screenshot", NULL};
static const char *screenshotfullcmd[] = { "sh", "-c", "cd $HOME;dwm-screenshot-full", NULL};
static const char *sleepcmd[] = { "dwm-suspend", NULL };
static const char *wificmd[] = { "st", "-e", "wsup-tui", NULL };

static const Key keys[] = {
	{ MODKEY,                       XK_F1,                  spawn, SHCMD(VOLMUTE) },
	{ MODKEY,                       XK_F2,                  spawn, SHCMD(VOLDOWN) },
	{ MODKEY,                       XK_F3,                  spawn, SHCMD(VOLUP) },
	{ MODKEY,                       XK_F4,                  spawn, SHCMD(MICMUTE) },
	/* modifier    r                key        function        argument */
	{ 0,                            XF86XK_AudioRaiseVolume, spawn, SHCMD(VOLUP) },
	{ 0,                            XF86XK_AudioLowerVolume, spawn, SHCMD(VOLDOWN) },
	{ 0,                            XF86XK_AudioMute,        spawn, SHCMD(VOLMUTE) },
	{ 0,                            XF86XK_AudioMicMute,     spawn, SHCMD(MICMUTE) },
	{ 0,                            XF86XK_AudioPlay,        spawn, {.v = playpausecmd } },
	{ 0,                            XF86XK_AudioPause,       spawn, {.v = playpausecmd } },
	{ 0,                            XF86XK_AudioNext,        spawn, {.v = nextcmd } },
	{ 0,                            XF86XK_AudioPrev,        spawn, {.v = prevcmd } },
	{ 0,                            XF86XK_AudioStop,        spawn, {.v = stopcmd } },
	{ 0,                            XF86XK_MonBrightnessUp,  spawn, {.v = brightupcmd } },
	{ 0,                            XF86XK_MonBrightnessDown,spawn, {.v = brightdowncmd } },
	{ Mod1Mask,                     XF86XK_MonBrightnessDown,spawn, SHCMD("dwm-redshift start") },
	{ Mod1Mask,                     XF86XK_MonBrightnessUp,  spawn, SHCMD("dwm-redshift stop") },
    { 0,                            XK_Print,  spawn,          {.v = screenshotcmd } },
    { ShiftMask,                    XK_Print,  spawn,          {.v = screenshotfullcmd } },
	{ MODKEY,                       XK_p,      spawn,          SHCMD("dwm-run") },
	{ MODKEY|ShiftMask,             XK_p,      spawn,          {.v = dmenucmd } },
	{ MODKEY,                       XK_Return, spawn,          {.v = termcmd } },
	{ MODKEY|ShiftMask,             XK_Return, spawn,          {.v = term1cmd } },
	{ MODKEY|ShiftMask|ControlMask, XK_Return, spawn,          {.v = term2cmd } },
	{ MODKEY,                       XK_s,      spawn,          {.v = sleepcmd } },
	{ MODKEY|ShiftMask,             XK_s,      spawnfloating,  {.v = &floatwin } },
	{ MODKEY|ShiftMask,             XK_k,      spawn,          {.v = keymapcmd } },
	{ MODKEY|ShiftMask,             XK_h,      spawn,          {.v = sthelpcmd } },
	{ MODKEY|ShiftMask,             XK_b,      spawn,          {.v = browsercmd} },
    { MODKEY|ShiftMask,             XK_e,      spawn,          {.v = fmcmd} },
    { MODKEY,                       XK_e,      spawn,          {.v = termfmcmd} },
    { MODKEY|ShiftMask,             XK_w,      spawn,          {.v = wificmd} },
	{ MODKEY,                       XK_b,      togglebar,      {0} },
	{ MODKEY,                       XK_j,      focusstack,     {.i = +1 } },
	{ MODKEY,                       XK_k,      focusstack,     {.i = -1 } },
	{ MODKEY,                       XK_i,      incnmaster,     {.i = +1 } },
	{ MODKEY,                       XK_d,      incnmaster,     {.i = -1 } },
	{ MODKEY,                       XK_h,      setmfact,       {.f = -0.05} },
	{ MODKEY,                       XK_l,      setmfact,       {.f = +0.05} },
	{ MODKEY,                       XK_z,      zoom,           {0} },
	{ MODKEY,                       XK_Tab,    view,           {0} },
	{ MODKEY,                       XK_q,      killclient,     {0} },
	{ MODKEY,                       XK_t,      setlayout,      {.v = &layouts[0]} },
	{ MODKEY,                       XK_f,      setlayout,      {.v = &layouts[1]} },
	{ MODKEY,                       XK_m,      setlayout,      {.v = &layouts[2]} },
	{ MODKEY,                       XK_space,  setlayout,      {0} },
	{ MODKEY|ShiftMask,             XK_space,  togglefloating, {0} },
	{ MODKEY,                       XK_0,      view,           {.ui = ~0 } },
	{ MODKEY|ShiftMask,             XK_0,      tag,            {.ui = ~0 } },
	{ MODKEY,                       XK_comma,  focusmon,       {.i = -1 } },
	{ MODKEY,                       XK_period, focusmon,       {.i = +1 } },
	{ MODKEY|ShiftMask,             XK_comma,  tagmon,         {.i = -1 } },
	{ MODKEY|ShiftMask,             XK_period, tagmon,         {.i = +1 } },
	{ MODKEY,                       XK_n,      nametag,        {0} },
	TAGKEYS(                        XK_1,                      0)
	TAGKEYS(                        XK_2,                      1)
	TAGKEYS(                        XK_3,                      2)
	TAGKEYS(                        XK_4,                      3)
	TAGKEYS(                        XK_5,                      4)
	TAGKEYS(                        XK_6,                      5)
	TAGKEYS(                        XK_7,                      6)
	TAGKEYS(                        XK_8,                      7)
	TAGKEYS(                        XK_9,                      8)
	{ MODKEY|ShiftMask,             XK_q,      quit,           {0} },
};

/* button definitions */
/* click can be ClkTagBar, ClkLtSymbol, ClkStatusText, ClkWinTitle, ClkClientWin, or ClkRootWin */
static const Button buttons[] = {
	/* click                event mask      button          function        argument */
	{ ClkLtSymbol,          0,              Button1,        setlayout,      {0} },
	{ ClkLtSymbol,          0,              Button3,        setlayout,      {.v = &layouts[2]} },
	{ ClkWinTitle,          0,              Button2,        zoom,           {0} },
	{ ClkStatusText,        0,              Button2,        spawn,          {.v = termcmd } },
	{ ClkClientWin,         MODKEY,         Button1,        movemouse,      {0} },
	{ ClkClientWin,         MODKEY,         Button2,        togglefloating, {0} },
	{ ClkClientWin,         MODKEY,         Button3,        resizemouse,    {0} },
	{ ClkTagBar,            0,              Button1,        view,           {0} },
	{ ClkTagBar,            0,              Button3,        toggleview,     {0} },
	{ ClkTagBar,            MODKEY,         Button1,        tag,            {0} },
	{ ClkTagBar,            MODKEY,         Button3,        toggletag,      {0} },
};

