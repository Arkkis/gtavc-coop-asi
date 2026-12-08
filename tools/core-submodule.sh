#!/bin/bash
# tools/core-submodule.sh [url] -- turns core/ from the symlink to ../gta-coop-core it was while the core had no commit into the real
# git submodule. Run it once, after gta-coop-core has its first commit. The url defaults to the sibling checkout ../gta-coop-core and
# is kept relative in .gitmodules (it then resolves against this repo's own remote: Arkkis/gta-coop-core beside it on GitHub); pass the
# GitHub url to record that instead. Afterwards a clone takes the core with: git clone --recursive <this repo>.
set -e
cd "$(dirname "$0")/.."
url=${1:-../gta-coop-core}
case $url in /*|*://*|git@*) src=$url;; *) src="$(cd "$(dirname "$url")" && pwd)/$(basename "$url")";; esac
[ -d "$src" ] && { git -C "$src" rev-parse HEAD > /dev/null 2>&1 || { echo "core-submodule.sh: $src has no commit yet: commit it first" >&2; exit 1; }; }
if [ -L core ]; then unlink core; git rm -q --cached core 2> /dev/null || true; elif [ -e core ]; then echo "core-submodule.sh: core/ is not the symlink (already a submodule?)" >&2; exit 1; fi
git -c protocol.file.allow=always submodule add "$src" core	# added from the absolute path: a relative url needs a remote this repo may not have yet
[ "$src" = "$url" ] || git config -f .gitmodules submodule.core.url "$url"	# .gitmodules keeps the relative url for later clones
git submodule sync core > /dev/null
echo "core/ is a submodule of $url at $(git -C core rev-parse --short HEAD); commit .gitmodules and core"
