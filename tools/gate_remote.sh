#!/usr/bin/env bash
# Runs `tools/build.sh gate-all` (then `progress-all`) on a faster build host,
# on a copy of this working tree that is proven byte-identical first. The
# pre-commit hook calls it for its gate step and falls back to the local gate
# when the host cannot be used.
#
#   exit 0    the gate passed on the build host (the progress files were
#             fetched back into this tree)
#   exit 1    the gate ran there and FAILED: a failure, never a fallback
#   exit 75   the host could not be used (unreachable, tree or compilers not
#             identical after the sync, the run was cut off): the caller runs
#             the gate here instead
#
# The host is a WSL distro reached through ssh: TLG_GATE_HOST (default
# `reach`), TLG_GATE_DISTRO (default `tlge`), TLG_GATE_USER (default `player`),
# with this repository at the same absolute path. TLG_GATE_HOST=none skips it.
# Nothing is trusted from the host but the gate's own exit status: the sources,
# configuration, tools and compiler binaries are hashed on both sides and must
# agree before the gate starts, and the base files are verified by the gate
# itself against config/sha256sums.<slug>.txt.
set -u

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
HOST="${TLG_GATE_HOST:-reach}"
DISTRO="${TLG_GATE_DISTRO:-tlge}"
RUSER="${TLG_GATE_USER:-player}"
UNUSABLE=75

[ "$HOST" = none ] && exit $UNUSABLE

say() { echo "gate_remote: $*"; }
remote() { ssh -o BatchMode=yes -o ConnectTimeout=8 "$HOST" wsl.exe -d "$DISTRO" -u "$RUSER" -- "$@"; }

# The paths the gate reads, apart from the compilers and the base files
# (tools/ghidra, a local install no gate step runs, is left out).
manifest_cmd='cd "$1" && { find src config tools docs \( -path tools/cc -o -path tools/ghidra \) -prune -o -type f ! -name "*.pyc" -print0; printf "%s\0" build.ninja build.sh README.md .clang-format; } | LC_ALL=C sort -z | xargs -0 sha256sum'
compilers_cmd='cd "$1" && find tools/cc/llvm-3.3-src/bin tools/cc/llvm-3.7.1-src/bin tools/cc/llvm-3.7.1-src-tools/bin tools/cc/llvm-3.7.1/bin tools/cc/shim -type f -print0 | LC_ALL=C sort -z | xargs -0 sha256sum | sha256sum'

TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

# The host's health, asked before anything is sent (2026-12-26: a full C: froze
# the shared VM and a gate hung in its layout step): the distro answers within
# 30 s, or within 60 s when asked again (a busy host answers late), and the
# system drive holds 10 GB or more.
alive() { timeout -k 5 "$1" ssh -o BatchMode=yes -o ConnectTimeout=8 "$HOST" wsl.exe -d "$DISTRO" -u "$RUSER" -- true >/dev/null 2>&1; }
# 2026-12-29: silent for 90 s once and answering in a second right after: asked for up to five minutes.
if ! alive 30 && ! alive 60 && ! alive 90 && ! alive 120; then
    say "$HOST is not reachable: the gate runs here"
    exit $UNUSABLE
fi
cstate="$(printf '%s\n' '$f=[int]((Get-PSDrive C).Free/1GB); $s=0; Get-ChildItem C:\Users\sshuser -Recurse -Force -File -ErrorAction SilentlyContinue | ForEach-Object { $s+=$_.Length }; Write-Output ("{0} {1}" -f $f, [int]($s/1MB))' | timeout -k 3 30 ssh -o BatchMode=yes -o ConnectTimeout=8 "$HOST" 'powershell -NoProfile -ExecutionPolicy Bypass -Command -' 2>/dev/null | tr -d '\r\0' | tail -1)"
cfree="${cstate%% *}"; cmine="${cstate##* }"
case "$cfree$cmine" in
'' | *[!0-9]*) ;;
*)
    # Our own footprint on C: is the measure, not the drive's free space (the
    # owner's page file moves that).
    if [ "$cmine" -gt 2048 ] || [ "$cfree" -lt 2 ]; then
        say "$HOST: our account holds $cmine MB on C: (limit 2048), C: has $cfree GB free (floor 2): not used"
        exit $UNUSABLE
    fi
    ;;
esac

bash -c "$manifest_cmd" _ "$ROOT" > "$TMP/local.txt" || exit $UNUSABLE
if ! printf '%s\n' "$manifest_cmd" | remote bash -s "$ROOT" > "$TMP/remote.txt" 2> "$TMP/remote.err"; then
    say "no tree at $ROOT on $HOST: the gate runs here"
    grep -av 'screen size is bogus' "$TMP/remote.err" | head -n 5 | sed 's/^/gate_remote:   /'
    exit $UNUSABLE
fi

# Files to send (new or changed here) and to remove (only there).
# A file sent takes the time of its arrival (tar -m), not its time here: the
# host's objects may be newer than an edit made here before the last sync, and
# ninja would then keep an object of the old text.
awk 'NR==FNR { r[$2] = $1; next } r[$2] != $1 { print $2 }' "$TMP/remote.txt" "$TMP/local.txt" > "$TMP/send.txt"
awk 'NR==FNR { l[$2] = 1; next } !($2 in l) { print $2 }' "$TMP/local.txt" "$TMP/remote.txt" > "$TMP/drop.txt"
say "sync to $HOST: $(wc -l < "$TMP/send.txt") file(s) sent, $(wc -l < "$TMP/drop.txt") removed"
if [ -s "$TMP/drop.txt" ]; then
    { printf 'cd "$1" || exit 1\n'; sed "s/'/'\\\\''/g; s/.*/rm -f -- '&'/" "$TMP/drop.txt"; } |
        remote bash -s "$ROOT" || exit $UNUSABLE
fi
if [ -s "$TMP/send.txt" ]; then
    (cd "$ROOT" && tar -cf - -T "$TMP/send.txt") | remote tar -xmf - -C "$ROOT" || exit $UNUSABLE
fi

# Proof that the host gates this tree with these compilers.
printf '%s\n' "$manifest_cmd" | remote bash -s "$ROOT" > "$TMP/remote2.txt" 2>/dev/null
if ! cmp -s "$TMP/local.txt" "$TMP/remote2.txt"; then
    say "the tree on $HOST is not identical after the sync: the gate runs here"
    exit $UNUSABLE
fi
LC="$(bash -c "$compilers_cmd" _ "$ROOT")"
RC="$(printf '%s\n' "$compilers_cmd" | remote bash -s "$ROOT" 2>/dev/null)"
if [ -z "$LC" ] || [ "$LC" != "$RC" ]; then
    say "the compilers on $HOST are not identical to these: the gate runs here"
    exit $UNUSABLE
fi
say "tree and compilers identical on $HOST ($(sha256sum < "$TMP/local.txt" | cut -c1-16)); gate-all there ..."

# Four gate workers, not twelve: the host's 16 GB is shared with other work there. Twelve held
# about 11 GB, and six still ran it out during the layout step while the workers' builds ran
# (2026-12-24, twice: its kernel ended processes for lack of memory).
# The three figures are read here, so a landing can run a lighter gate when the host is busy.
# The game module's unit IR (29,000 small files, 1.3 GB) may stand in memory on the host:
# build/<slug>/game/ir a link to a tmpfs folder, kept across a restart of the host's
# distro by the archive ir.tar beside it. Read cold from the host's hard disk the module
# link took 60 to 75 minutes (2026-12-27, landings 2532 and 2534). Where the link's folder
# is empty the archive is unpacked first; after the gate the archive is written again.
# A host without the link is untouched.
IRMEM='for g in build/*/game; do [ -L "$g/ir" ] || continue; t="$(readlink "$g/ir")"; [ -d "$t" ] || mkdir -p "$t" || exit 1; if [ -z "$(ls -A "$t" 2>/dev/null)" ] && [ -f "$g/ir.tar" ]; then tar -xf "$g/ir.tar" -C "$t" || exit 1; fi; done'
IRKEEP='for g in build/*/game; do [ -L "$g/ir" ] || continue; tar --format=posix -cf "$g/ir.tar.new" -C "$(readlink "$g/ir")" . && mv "$g/ir.tar.new" "$g/ir.tar"; done'
printf 'cd "$1" || exit 1\n%s\nTLG_JOBS=%s TLG_LOAD=%s TLG_GATE_WORKERS=%s tools/build.sh gate-all\nrc=$?\n%s\necho "TLG_GATE_EXIT=$rc"\n' "$IRMEM" \
    "${TLG_GATE_JOBS:-20}" "${TLG_GATE_LOAD:-40}" "${TLG_GATE_WORKERS:-4}" "$IRKEEP" |
    remote bash -s "$ROOT" 2>&1 | tee "$TMP/gate.log"
RESULT="$(grep -a '^TLG_GATE_EXIT=' "$TMP/gate.log" | tail -n 1 | tr -d '\r')"
case "$RESULT" in
    TLG_GATE_EXIT=0) ;;
    TLG_GATE_EXIT=*)
        say "GATE FAILED on $HOST (${RESULT#TLG_GATE_EXIT=})"
        exit 1
        ;;
    *)
        say "the run on $HOST was cut off before the gate reported: the gate runs here"
        exit $UNUSABLE
        ;;
esac

# The tree must not have changed here while the gate ran there.
bash -c "$manifest_cmd" _ "$ROOT" > "$TMP/local2.txt"
if ! cmp -s "$TMP/local.txt" "$TMP/local2.txt"; then
    say "this tree changed while the gate ran on $HOST: the gate runs here"
    exit $UNUSABLE
fi

# The progress files come from the gate's build, which is there. The unit IR is unpacked again
# where its folder is empty: the host's distro stops when no session has held it for about a
# minute, the tmpfs goes with it, and the hashing above can take longer than that. Without the
# IR the gate's answer is not reused and the whole module is rebuilt, past the bound below
# (2026-12-30, landings 2792 and 2794).
if printf 'cd "$1" || exit 1\n%s\nTLG_JOBS=${TLG_GATE_JOBS:-20} TLG_LOAD=${TLG_GATE_LOAD:-40} timeout -k 5 ${TLG_PROGRESS_BOUND:-240} tools/build.sh progress-all > build/progress_refresh.log 2>&1 || exit 1\ntar -cf - README.md docs/*/PROGRESS.md docs/*/progress.json\n' "$IRMEM" |
    remote bash -s "$ROOT" > "$TMP/progress.tar" 2>/dev/null && [ -s "$TMP/progress.tar" ]; then
    tar -xf "$TMP/progress.tar" -C "$ROOT" && say "progress files fetched from $HOST"
else
    say "progress refresh on $HOST failed (non-fatal): its output is build/progress_refresh.log there"
fi
say "gate passed on $HOST"
exit 0
