#!/bin/sh
# Integration tests for lsh.
#
# Usage: tests/run_tests.sh [path-to-lsh]

set -u

BIN=${1:-./lsh}
pass=0
fail=0

if [ ! -x "$BIN" ]; then
    printf 'error: %s is not executable (run make first)\n' "$BIN" >&2
    exit 1
fi

TEST_TMPDIR=$(mktemp -d "${TMPDIR:-/tmp}/lsh-test.XXXXXX")
TEST_TMPDIR=$(cd "$TEST_TMPDIR" && pwd -P)
trap 'rm -rf "$TEST_TMPDIR"' EXIT HUP INT TERM

ok() {
    pass=$((pass + 1))
    printf 'ok %d - %s\n' "$pass" "$1"
}

not_ok() {
    fail=$((fail + 1))
    printf 'not ok - %s\n' "$1"
    shift
    for line in "$@"; do
        printf '  %s\n' "$line"
    done
}

# check <name> <input> <expected substring>
check() {
    name=$1
    input=$2
    expected=$3
    output=$(printf '%b' "$input" | "$BIN" 2>&1)
    status=$?

    if [ "$status" -ne 0 ]; then
        not_ok "$name" "exit status: $status" "output: $output"
        return
    fi

    case "$output" in
        *"$expected"*) ok "$name" ;;
        *) not_ok "$name" "expected substring: $expected" "output: $output" ;;
    esac
}

# check_absent <name> <input> <unexpected substring>
check_absent() {
    name=$1
    input=$2
    unexpected=$3
    output=$(printf '%b' "$input" | "$BIN" 2>&1)
    status=$?

    if [ "$status" -ne 0 ]; then
        not_ok "$name" "exit status: $status" "output: $output"
        return
    fi

    case "$output" in
        *"$unexpected"*) not_ok "$name" "unexpected substring: $unexpected" "output: $output" ;;
        *) ok "$name" ;;
    esac
}

check 'runs external commands' 'echo hello world\nexit\n' 'hello world'
check 'help lists builtins' 'help\nexit\n' 'The following are built in:'
check 'cd changes the working directory' "cd $TEST_TMPDIR\npwd\nexit\n" "$TEST_TMPDIR"
check 'cd without an argument reports an error' 'cd\nexit\n' 'expected argument to "cd"'
check 'unknown commands report an error' 'lsh-no-such-command\nexit\n' 'lsh:'
check 'empty and whitespace-only lines are ignored' '\n   \t \necho survived\nexit\n' 'survived'
check_absent 'exit stops the command loop' 'exit\necho should-not-run\n' 'should-not-run'

long_arg=$(printf '%2048s' '' | tr ' ' 'a')
check 'reads lines longer than the initial buffer' "echo $long_arg\nexit\n" "$long_arg"

many_args=
i=1
while [ "$i" -le 100 ]; do
    many_args="$many_args arg$i"
    i=$((i + 1))
done
check 'handles more than 64 arguments' "echo$many_args\nexit\n" 'arg100'

if command -v timeout >/dev/null 2>&1; then
    output=$(printf 'echo eof-ok\n' | timeout 5 "$BIN" 2>&1)
    status=$?
    case "$status:$output" in
        0:*eof-ok*) ok 'exits cleanly on EOF' ;;
        *) not_ok 'exits cleanly on EOF' "exit status: $status" "output: $output" ;;
    esac
else
    printf 'skip - exits cleanly on EOF (timeout not available)\n'
fi

printf '\n%d passed, %d failed\n' "$pass" "$fail"

[ "$fail" -eq 0 ]
