#!/bin/bash
# tools/core-dev.sh link|pin|status -- working on the core and this game together, with core/ recorded as a git submodule.
#   link    core/ becomes the symlink to the sibling checkout ../gta-coop-core again (one working copy of the core for every game
#           repo, uncommitted core work builds and tests at once); git keeps the recorded submodule commit and does not look at core/
#   pin     records ../gta-coop-core's HEAD as the submodule commit (run before committing this repo, after committing the core)
#   status  what is recorded, what the sibling checkout is at
# A fresh clone (git clone --recursive) has the real submodule and needs none of this.
set -e
cd "$(dirname "$0")/.."
sib=../gta-coop-core
case $1 in
link)
	[ -L core ] && { echo "core/ is the symlink already"; exit 0; }
	git -C "$sib" rev-parse HEAD > /dev/null
	[ -z "$(git -C core status --porcelain 2> /dev/null)" ] || { echo "core-dev.sh: core/ has changes of its own: move them to $sib first" >&2; exit 1; }
	git submodule deinit -q -f core 2> /dev/null || true
	[ -d core ] && rmdir core
	ln -s "$sib" core
	git update-index --skip-worktree core
	echo "core/ -> $sib (recorded commit $(git ls-files -s core | cut -c8-14))";;
pin)
	sha=$(git -C "$sib" rev-parse HEAD)
	[ -z "$(git -C "$sib" status --porcelain)" ] || echo "core-dev.sh: note: $sib has uncommitted changes, they are not in the pinned commit" >&2
	git update-index --no-skip-worktree core
	git update-index --cacheinfo 160000,"$sha",core
	[ -L core ] && git update-index --skip-worktree core
	echo "core pinned at $(echo "$sha" | cut -c1-7): commit this repo";;
status)
	echo "recorded $(git ls-files -s core | cut -c8-14), sibling $(git -C "$sib" rev-parse --short HEAD), core/ is $([ -L core ] && echo the symlink || echo a checkout)";;
*)	sed -n '2,7p' "$0"; exit 1;;
esac
