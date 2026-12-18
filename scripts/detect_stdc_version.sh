#!/usr/bin/env bash
set -euo pipefail

usage() {
    cat <<'EOF'
Usage:
  detect-stdc-version.sh [OPTIONS] [COMPILER [COMPILER_ARGS...]]

Options:
  --standard STD          Minimum required C standard (c99, c11, c17, c23)
  --runner CMD            Execution runner (wine, qemu, etc.)
  --runner-arg ARG        Additional runner argument (repeatable)
  --suffix EXT            Target executable suffix (.exe, etc.)
  --help                  Show this help

Environment:
  CC                      Compiler command (default: cc)
  CFLAGS                  Additional compiler flags (whitespace-separated)

Examples:
  ./detect-stdc-version.sh
  ./detect-stdc-version.sh --standard c11
  ./detect-stdc-version.sh --standard c23 gcc -O2
  CC=clang ./detect-stdc-version.sh --standard c17
  ./detect-stdc-version.sh --runner wine --suffix .exe \
      --standard c23 x86_64-w64-mingw32-gcc
  ./detect-stdc-version.sh --runner qemu-arm \
      --runner-arg -L \
      --runner-arg /usr/arm-linux-gnueabihf \
      --standard c11 arm-linux-gnueabihf-gcc
EOF
}

# Standard version thresholds.
declare -A standards=(
    [c99]=199901
    [c11]=201112
    [c17]=201710
    [c23]=202000
)
default_standard=c11

standard=""
runner=()
suffix=""
suffix_set=0
compiler=()

# Parse options.
while (($#)); do
    case "$1" in
        --standard)
            shift
            (($#)) || { usage >&2; exit 2; }
            standard="${1,,}"
            shift
            ;;
        --runner)
            shift
            (($#)) || { usage >&2; exit 2; }
            runner+=("$1")
            shift
            ;;
        --runner-arg)
            shift
            (($#)) || { usage >&2; exit 2; }
            runner+=("$1")
            shift
            ;;
        --suffix)
            shift
            (($#)) || { usage >&2; exit 2; }
            suffix="$1"
            suffix_set=1
            shift
            ;;
        --help|-h)
            usage
            exit 0
            ;;
        --)
            shift
            compiler=("$@")
            break
            ;;
        *)
            compiler=("$@")
            break
            ;;
    esac
done

if [[ -z "$standard" ]]; then
    echo "Checking for $default_standard" >&2
    standard="$default_standard"
fi

# Validate requested standard.
if [[ -n "$standard" ]] && [[ ! ${standards[$standard]+_} ]]; then
    echo "Error: unsupported C standard: $standard" >&2
    echo "Supported standards: ${!standards[*]}" >&2
    exit 2
fi

# Default compiler.
if ((${#compiler[@]} == 0)); then
    read -r -a compiler <<< "${CC:-cc}"
fi

# Infer executable suffix from host if unspecified.
if (( ! suffix_set )); then
    case "$(uname -s)" in
        MINGW*|MSYS*|CYGWIN*) suffix=".exe" ;;
        *)                    suffix="" ;;
    esac
fi

# Create temporary workspace.
tmpdir="$(mktemp -d)"
trap 'rm -rf "$tmpdir"' EXIT

src="$tmpdir/probe.c"
exe="$tmpdir/probe$suffix"

# Generate probe program.
cat > "$src" <<'EOF'
#include <stdio.h>

int main(void)
{
#ifdef __STDC_VERSION__
    printf("%ld\n", (long)__STDC_VERSION__);
#else
    printf("0\n");
#endif
    return 0;
}
EOF

# Optional compiler flags.
cflags=()
if [[ -n "${CFLAGS:-}" ]]; then
    read -r -a cflags <<< "$CFLAGS"
fi

# Compile using compiler's default standard.
"${compiler[@]}" "${cflags[@]}" "$src" -o "$exe"

# Execute natively or through configured runner.
version="$("${runner[@]}" "$exe")"

# Validate output.
if [[ ! "$version" =~ ^[0-9]+$ ]]; then
    echo "Error: invalid __STDC_VERSION__: $version" >&2
    exit 1
fi

# Check requested standard.
if [[ -n "$standard" ]]; then
    required="${standards[$standard]}"

    if (( version < required )); then
        echo "Error: compiler default does not meet $standard." >&2
        echo "Detected __STDC_VERSION__: $version" >&2
        echo "Required minimum: $required" >&2
        exit 1
    fi
    # Print requested version.
    printf '%s\n' "$required"
    exit 0
fi

# Print detected version.
printf '%s\n' "$version"
