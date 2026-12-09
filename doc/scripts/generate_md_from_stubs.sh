#!/bin/bash

set -euo pipefail # Exit on error, unset variable, or pipe failure

usage() {
    echo "Usage: generate_md_from_stubs.sh <path/to/stubs/dir> <package.name> [markdown file directory. Default is current dir]"
    echo "  <path/to/stubs/dir>: The directory containing the generated stubs (e.g., ./stubs)"
    echo "  <package.name>: The package name to generate markdown documentation for (e.g., Sofa.ImGui)"
    echo "  [markdown file directory]: The directory to output the generated markdown file (default: current directory)"
    echo "  [pydoc config file.yml]: The config file for pydoc-markdown  (default: ./pydoc-markdown-config.yml)"
    echo "Example: $0 ./stubs Sofa.ImGui ./docs"
    echo "This will generate a markdown documentation file of Sofa.ImGui named doc_Sofa_ImGui.md in the ./docs directory from the stubs in ./stubs"
}

if [ "$#" -ge 1 ]; then
    STUBS_DIR="$1"
    PCKAGE_NAME="$2"
    MD_DIR=${3-$(pwd)}
    CONFIG_FILE="${4-$(pwd)/pydoc-markdown-config.yml}"
else
    usage; exit 1
fi

MD_NAME="doc_${PCKAGE_NAME//./_}.md"

echo "----------------------------------------------------------------------"
echo "Generating markdown documentation from stubs in $STUBS_DIR"
echo "Config file: $CONFIG_FILE"
echo "Markdown file name: $MD_NAME"
echo "Markdown file directory: $MD_DIR"
echo "Resulting Markdown file path: $MD_DIR/$MD_NAME"
echo "----------------------------------------------------------------------"

output_path="$MD_DIR/$MD_NAME"

[[ -d "$STUBS_DIR" ]] || { echo "Error: Stubs directory '$STUBS_DIR' does not exist."; exit 1; }
[[ -f "$CONFIG_FILE" ]] || { echo "Error: Config file '$CONFIG_FILE' does not exist."; exit 1; }

# We need to convert the .pyi files to .py files because pydoc-markdown does not support .pyi files
stub_root=$STUBS_DIR
doc_root="$(mktemp -d)"
trap "rm -r '$doc_root'" EXIT

if command -v cygpath >/dev/null 2>&1; then
    output_path="$(cygpath -w "$output_path")"
    doc_root="$(cygpath -w "$doc_root")"
    stub_root="$(cygpath -w "$stub_root")"
fi
cp -a "$stub_root/." "$doc_root/"

find "$doc_root" -type f -name '*.pyi' -print0 |
  while IFS= read -r -d '' file; do
    mv "$file" "${file%.pyi}.py"
  done


pydoc-markdown -I "$doc_root" \
  -p $PCKAGE_NAME $CONFIG_FILE  -v > "$output_path"