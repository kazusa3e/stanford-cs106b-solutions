#!/usr/bin/env bash
set -euo pipefail
umask 077

: "${CS106_LIBRARY_DIR:?Run this script inside the Nix development shell.}"
: "${CS106_QTCREATOR_KIT:?Run this script inside the Nix development shell.}"
repo=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
state="$repo/.qtcreator"
export XDG_DATA_HOME="$state/data" XDG_CONFIG_HOME="$state/config" XDG_CACHE_HOME="$state/cache"
mkdir -p "$XDG_DATA_HOME" "$XDG_CONFIG_HOME" "$XDG_CACHE_HOME" "$state/settings"

link="$XDG_DATA_HOME/cs106"
if [ -e "$link" ] && [ ! -L "$link" ]; then
  printf 'Refusing to replace %s with a symlink.\n' "$link" >&2
  exit 1
fi
ln -sfnT -- "$CS106_LIBRARY_DIR" "$link"

work=$(mktemp -d "${XDG_RUNTIME_DIR:-/tmp}/cs106-gui.XXXXXX")
ide_pid=
wm_pid=
vnc_pid=
cleanup() {
  for pid in "$ide_pid" "$wm_pid" "$vnc_pid"; do
    [ -n "$pid" ] || continue
    kill "$pid" 2>/dev/null || true
    wait "$pid" 2>/dev/null || true
  done
  rm -rf -- "$work"
}
trap cleanup EXIT
trap 'exit 130' INT
trap 'exit 143' TERM
trap 'exit 129' HUP

export DISPLAY=:73 XAUTHORITY="$work/Xauthority" QT_QPA_PLATFORM=xcb
unset WAYLAND_DISPLAY
vnc_address=100.66.0.4
vnc_port=5973
password=$(python3 -c 'import secrets; print(secrets.token_hex(4))')
printf '%s\n' "$password" | vncpasswd -f >"$work/passwd"
touch "$XAUTHORITY"
xauth add "$DISPLAY" . "$(python3 -c 'import secrets; print(secrets.token_hex(16))')"

Xvnc "$DISPLAY" -auth "$XAUTHORITY" -nolisten tcp \
  -interface "$vnc_address" -UseIPv6 no -rfbport "$vnc_port" -SecurityTypes VncAuth \
  -PasswordFile "$work/passwd" -geometry 1280x800 \
  -displayfd 3 3>"$work/ready" >"$work/vnc.log" 2>&1 &
vnc_pid=$!
for _ in {1..50}; do
  [ -s "$work/ready" ] && break
  kill -0 "$vnc_pid" 2>/dev/null || break
  sleep 0.1
done
[ -s "$work/ready" ] || { tail -40 "$work/vnc.log"; exit 1; }
printf 'VNC address: %s::%s. Session password: %s\n' "$vnc_address" "$vnc_port" "$password"

openbox --sm-disable >"$work/openbox.log" 2>&1 &
wm_pid=$!
cd "$repo"
qtcreator -notour -settingspath "$state/settings" -installsettingspath "$CS106_QTCREATOR_KIT" &
ide_pid=$!
wait "$ide_pid"
