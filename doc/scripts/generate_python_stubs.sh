#!/bin/bash

set -euo pipefail # Exit on error, unset variable, or pipe failure

usage() {
    echo "Usage: $0 <module> [stubs-dir] [--extra-pythonpath EXTRAPATH] [--extra-import MODULE]..."
    echo "  <module>: The module to generate stubs for (e.g., Sofa.ImGui)"
    echo "  [stubs-dir]: The directory to output the generated stubs (default: ./stubs)"
    echo "  [--extra-pythonpath EXTRAPATH]: Optional additional paths to include in PYTHONPATH"
    echo "  [--extra-import MODULE]: Optional additional modules to import for type hints (can be specified multiple times)"
    echo "Example: $0 Sofa.ImGui ./stubs --extra-pythonpath ./extra_path --extra-import Sofa.SofaConstraintSolver --extra-import Sofa.SoftRobots"
}

[[ $# -ge 1 ]] || usage
MODULE="$1"
shift
STUBS_DIR="./stubs"
if [[ $# -ge 1 && $1 != --* ]]; then
    STUBS_DIR="$1"
    shift
fi

EXTRA_PYTHONPATH=""
EXTRA_IMPORTS=()
while [ "$#" -gt 0 ]; do
    if [[ "$1" == "--extra-pythonpath" ]]; then
        if [ "$#" -lt 2 ]; then usage; exit 1; fi
        EXTRA_PYTHONPATH="$2"
        shift 2
    elif [[ "$1" == "--extra-import" ]]; then
        if [ "$#" -lt 2 ]; then usage; exit 1; fi
        EXTRA_IMPORTS+=("$2")
        shift 2
    else
        usage; exit 1
    fi
done

echo "----------------------------------------------------------------------"
echo "Generating pyi stubs into $STUBS_DIR"
echo "Module: $MODULE"
echo "Extra PYTHONPATH: $EXTRA_PYTHONPATH"
echo "Extra imports: ${EXTRA_IMPORTS[*]:-none}"
echo "----------------------------------------------------------------------"

# creates a temp dir in /tmp
preload_dir="$(mktemp -d)"
preload_path="$preload_dir"
path_sep=':'

if command -v cygpath >/dev/null 2>&1; then
    preload_path="$(cygpath -w "$preload_dir")"
    STUBS_DIR="$(cygpath -w "$STUBS_DIR")"
    [[ -z "$EXTRA_PYTHONPATH" ]] || EXTRA_PYTHONPATH="$(cygpath -w "$EXTRA_PYTHONPATH")"
    path_sep=';'
fi
  
# deletes preload_path on script exit
trap 'rm -f "$preload_path/sitecustomize.py"; rm -r "$preload_path"' EXIT

export PYTHONPATH="${EXTRA_PYTHONPATH:+$EXTRA_PYTHONPATH$path_sep}${PYTHONPATH:+$path_sep$PYTHONPATH}"

# adds import for type hints in Sofa ImGui into sitecustomize. See https://docs.python.org/3/library/site.html#module-sitecustomize
: > "$preload_path/sitecustomize.py"
for import_module in "${EXTRA_IMPORTS[@]}"; do
    printf 'import %s\n' "$import_module" >> "$preload_path/sitecustomize.py"
done

export PYTHONPATH="$preload_path${PYTHONPATH:+$path_sep$PYTHONPATH}"

echo "PYTHONPATH: $PYTHONPATH"

python -c "import sys; print(sys.path)"

# runs pybind11-stubgen on Sofa.ImGui
pybind11-stubgen \
  --output-dir "$STUBS_DIR" \
  "$MODULE"
