#!/usr/bin/env bash
# port/app/link_linux.sh: native 64-bit (x86_64) Linux final link -> tmp/probe64/halo3_probe.
# Reads stage-1 source/ + third_party/ objects from build-pc/lin64 and adds port/app/features (plus port/tests/sim when present).
set -euo pipefail
repo=$(cd "$(dirname "$0")/../.." && pwd)
app=$repo/port/app
tests_sim=$repo/port/tests/sim
tests_ipc=$repo/port/tests/ipc
build=${PROBE64_BUILD:-$repo/build-pc/lin64}
probe=${PROBE64_OUT:-$repo/tmp/probe64}
out=$probe/stage1
ms_map=$repo/port/sdk/runtime/ms_libc_linux64.map
jobs=${PROBE64_JOBS:-8}
mkdir -p "$out" "$probe/obj" "$probe/elf"
cd "$build"

# Compile the 4 IPC-instrumented units directly from source with -DHALO3_TEST_IPC=1 when port/tests/ipc exists.
has_ipc=0
if [ -f "$tests_sim/h3_test_ipc.cpp" ] && [ -f "$tests_ipc/hooks.h" ]; then
  has_ipc=1
  ipc_src=$probe/ipc
  mkdir -p "$ipc_src"
fi

opt_level=2
if grep -q '^CMAKE_BUILD_TYPE:STRING=Release$' "$build/CMakeCache.txt" 2>/dev/null; then
  opt_level=3
fi
has_bitcode=0
if [ -s "$build/stage1/objects.txt" ] && grep -q 'LLVM.*bitcode' < <(file -f "$build/stage1/objects.txt" 2>/dev/null); then
  has_bitcode=1
fi

# 1. IPC hook wrappers + optional -O0 bisection overrides (PROBE_O0_UNITS=<extended regex over repo-relative paths>).
#    Normal builds use stage-1's source/ and third_party/ objects directly without recompiling overrides.
: > "$out/subst.txt"
: > "$out/subst-raw.txt"
o0=${PROBE_O0_UNITS:-}
{ if [ "$has_ipc" = 1 ]; then printf '%s\n' source/game/game.cpp source/cache/cache_files.cpp source/cseries/async_helpers.cpp; fi
  [ -z "$o0" ] || grep -o "^build CMakeFiles/halo3_game.dir$repo/[^:]*\.cpp\.o:" build.ninja \
    | sed "s|^build CMakeFiles/halo3_game.dir$repo/||; s|\.o:\$||" | grep -E "$o0" || true; } | sort -u > "$out/units.txt"
while IFS= read -r rel <&3; do
  orig=$repo/$rel
  src=$orig
  ipc_flags=
  if [ "$has_ipc" = 1 ]; then
    case $rel in
      source/game/game.cpp|source/cache/cache_files.cpp|source/cseries/async_helpers.cpp)
        ipc_flags=" -DHALO3_TEST_IPC=1 -include '$tests_ipc/hooks.h'" ;;
    esac
  fi
  objrel=CMakeFiles/halo3_game.dir$repo/$rel.o
  block=$(awk -v key="build $objrel:" 'index($0, key) == 1 { on = 1; next } on && /^build / { exit } on { print }' build.ninja)
  [ -n "$block" ] || { echo "link_linux: no build block for $rel" >&2; exit 1; }
  get() { printf '%s\n' "$block" | sed -n "s/^  $1 = //p"; }
  obj=$probe/obj/$rel.o elf=$probe/elf/$rel.o optimize=
  if [ -n "$o0" ] && printf '%s\n' "$rel" | grep -qE "$o0"; then obj=$probe/obj-O0/$rel.o elf=$probe/elf-O0/$rel.o optimize=" -O0"; fi
  mkdir -p "$(dirname "$obj")" "$(dirname "$elf")"
  recipe="$src$optimize$ipc_flags $(get FLAGS)"
  if [ ! "$obj" -nt "$src" ] || [ "$(cat "$obj.recipe" 2>/dev/null)" != "$recipe" ] ||
     [[ -n $ipc_flags && $tests_ipc/hooks.h -nt $obj ]] ||
     [ "$(find "$repo/source" "$repo/third_party" "$repo/port/sdk/include" "$repo/port/sdk/xbox-api/include" -newer "$obj" -name '*.h' | head -1)" ]; then
    echo "link_linux: compile $rel${optimize:+ ($optimize)}"
    eval "clang++ --target=x86_64-linux-gnu $(get DEFINES) -iquote $(dirname "$orig") $(get INCLUDES) $(get FLAGS)$optimize$ipc_flags -c '$src' -o '$obj'"
    printf '%s\n' "$recipe" > "$obj.recipe"
  fi
  if [ "$has_bitcode" = 1 ]; then
    printf '%s\t%s\n' "$build/$objrel" "$obj" >> "$out/subst-raw.txt"
  else
    "$repo/port/build/elf-names.sh" "$obj" "$elf" "$ms_map"
    printf '%s\t%s\n' "$build/stage1/elf/${objrel#CMakeFiles/}" "$elf" >> "$out/subst.txt"
  fi
done 3< "$out/units.txt"
echo "link_linux: $(wc -l < "$out/units.txt") overrides (source/ and third_party/ built directly by stage-1)"

# Title feature hooks (port/app/features/*.cpp) + dev test scenarios (port/tests/sim/*.cpp, when present).
ref=CMakeFiles/halo3_game.dir$repo/source/effects/particle_system.cpp.o
block=$(awk -v key="build $ref:" 'index($0, key) == 1 { on = 1; next } on && /^build / { exit } on { print }' build.ninja)
get() { printf '%s\n' "$block" | sed -n "s/^  $1 = //p"; }
extra_defines=$(get DEFINES)
extra_includes=$(get INCLUDES)
extra_flags=$(get FLAGS)
extra_defs=
if grep -qE '^(CMAKE_BUILD_TYPE:STRING=Release|HALO3_RELEASE_BUILD:BOOL=ON)$' "$build/CMakeCache.txt" 2>/dev/null; then
  extra_defs="-DHALO3_RELEASE_BUILD=1"
fi
deps_stale() {
  local obj=$1 dep=$2 f
  [ ! -f "$obj" ] || [ ! -f "$dep" ] && return 0
  while IFS= read -r f; do
    [ -n "$f" ] && { [ ! -f "$f" ] || [ "$f" -nt "$obj" ]; } && return 0
  done < <(awk '{ sub(/^[^:]*:[ \t]*/, ""); gsub(/\\$/, ""); for (i = 1; i <= NF; i++) print $i }' "$dep")
  return 1
}
logo_png=$probe/h3_hd_logo.png
bungie_png=$probe/bungie_hd_logo.png
bash "$app/render-menu-logos.sh" "$probe"
compile_extra_one() {
  local src=$1
  local name obj elf
  name=$(basename "$src")
  obj=$probe/obj/extra_$name.o
  elf=$probe/elf/extra_$name.o
  if [ ! "$obj" -nt "$src" ] || deps_stale "$obj" "$obj.d" ||
     [ "$(cat "$obj.defs" 2>/dev/null)" != "$extra_defs $extra_flags" ] ||
     { [ "$name" = "h3_hd_logo.cpp" ] && { { [ -f "$logo_png" ] && [ "$logo_png" -nt "$obj" ]; } || { [ -f "$bungie_png" ] && [ "$bungie_png" -nt "$obj" ]; }; }; }; then
    echo "link_linux: compile feature $name"
    eval "CCACHE_DISABLE=1 clang++ --target=x86_64-linux-gnu $extra_defines $extra_defs $extra_includes $extra_flags -include '$repo/port/sdk/runtime/port_abi.h' -iquote '$repo/port/sdk' --embed-dir='$probe' -MMD -MF '$obj.d' -c '$src' -o '$obj'"
    printf '%s\n' "$extra_defs $extra_flags" > "$obj.defs"
  fi
  if [ "$has_bitcode" = 0 ]; then
    "$repo/port/build/elf-names.sh" "$obj" "$elf" "$ms_map"
  fi
}
pids=()
: > "$out/extra.txt"
: > "$out/extra-raw.txt"
for src in "$app"/features/*.cpp "$tests_sim"/*.cpp; do
  [ -e "$src" ] || continue
  if [ "$(basename "$src")" = "test_hooks_noop.cpp" ] && [ -f "$tests_sim/sim_scenario.cpp" ] && [ -f "$tests_sim/h3_test_ipc.cpp" ]; then
    continue
  fi
  compile_extra_one "$src" &
  pids+=($!)
  if [ "${#pids[@]}" -ge "$jobs" ]; then
    wait "${pids[0]}"
    pids=("${pids[@]:1}")
  fi
  echo "$probe/obj/extra_$(basename "$src").o" >> "$out/extra-raw.txt"
  echo "$probe/elf/extra_$(basename "$src").o" >> "$out/extra.txt"
done
for pid in "${pids[@]}"; do
  wait "$pid"
done

# Host-side renderer hook and Unix socket server use the native Linux ABI and libc headers.
if [ "$has_ipc" = 1 ]; then
  unit=port/sdk/d3d/vulkan_device.cpp
  objrel=CMakeFiles/halo3_gpu.dir$repo/$unit.o
  block=$(awk -v key="build $objrel:" 'index($0,key)==1 {on=1;next} on && (/^$/ || /^build /) {exit} on {print}' build.ninja)
  [[ -n $block ]] || { echo "link_linux: missing build flags for $unit" >&2; exit 1; }
  src=$repo/$unit
  obj=$ipc_src/${unit##*/}.o
  if [[ ! $obj -nt $src || ! $obj -nt $build/$objrel || ! $obj -nt $tests_ipc/hooks.h ]]; then
    echo "link_linux: compile ${unit##*/} (IPC hook)"
    eval "clang++ --target=x86_64-linux-gnu $(get DEFINES) $(get INCLUDES) $(get FLAGS) -DHALO3_TEST_IPC=1 -include '$tests_ipc/hooks.h' -iquote '$(dirname "$src")' -c '$src' -o '$obj'"
  fi
  printf '%s\t%s\n' "$build/$objrel" "$obj" >> "$out/subst-raw.txt"
  printf '%s\t%s\n' "$build/stage1/elf/${objrel#CMakeFiles/}" "$obj" >> "$out/subst.txt"

  obj=$ipc_src/server.o
  if [ ! "$obj" -nt "$app/link_linux.sh" ] || [ ! "$obj" -nt "$tests_ipc/server.cpp" ] || deps_stale "$obj" "$obj.d"; then
    echo "link_linux: compile ipc/server.cpp"
    clang++ --target=x86_64-linux-gnu -std=c++17 -O2 -g -fPIC -mstackrealign -MMD -MF "$obj.d" -c "$tests_ipc/server.cpp" -o "$obj"
  fi
  echo "$obj" >> "$out/extra.txt"
  echo "$obj" >> "$out/extra-raw.txt"
fi

printf '{\n  global: _IO_stdin_used;\n  local: *;\n};\n' > "$out/hide.ver"
stdcxx=()
if [ -f "$(clang++ --target=x86_64-linux-gnu -print-file-name=libstdc++.a)" ]; then
  stdcxx=(-static-libstdc++ -static-libgcc)
fi

lto_link_flags=()
if [ "$has_bitcode" = 1 ]; then
  if [ -s "$out/subst-raw.txt" ]; then
    awk -F'\t' 'FNR == NR { s[$1] = $2; next } ($0 in s) { print s[$0]; next } { print }' \
      "$out/subst-raw.txt" "$build/stage1/objects.txt" > "$out/raw-objects.txt"
  else
    cp "$build/stage1/objects.txt" "$out/raw-objects.txt"
  fi
  { grep -v 'ipc/server\.o$' "$out/extra-raw.txt" || true
    grep -E "($build/CMakeFiles/(halo3_game|halo3_sdk)\\.dir/|$probe/obj(-O0)?/)" "$out/raw-objects.txt" || true
  } > "$out/ms-objects.txt"
  { grep -vE "($build/CMakeFiles/(halo3_game|halo3_sdk)\\.dir/|$probe/obj(-O0)?/)" "$out/raw-objects.txt" || true
    grep 'ipc/server\.o$' "$out/extra-raw.txt" || true
  } > "$out/host-objects.txt"
  "$repo/port/build/lto-ms-elf.sh" \
    --ms-list "$out/ms-objects.txt" \
    --host-list "$out/host-objects.txt" \
    --out-dir "$out/lto-ms" \
    --out-list "$out/ms-elf.txt" \
    --cache-dir "$build/stage1/lto-cache-ms" \
    --opt "$opt_level" \
    --jobs "$jobs" \
    --ms-map "$ms_map" \
    --deny-list "$repo/port/sdk/runtime/host-deny-linux.txt" \
    --keep-exports 0
  cat "$out/ms-elf.txt" "$out/host-objects.txt" > "$out/objects-elf.txt"
  objects=$out/objects-elf.txt
  mkdir -p "$build/stage1/lto-cache-host"
  lto_link_flags=(-Wl,--thinlto-jobs="$jobs",--thinlto-cache-dir="$build/stage1/lto-cache-host",--lto-O"$opt_level",--undefined=port_stub_called)
  { cat "$out/ms-elf.txt"
    grep 'ipc/server\.o$' "$out/host-objects.txt" || true
  } > "$out/elf-check.txt"
  xargs -a "$out/elf-check.txt" llvm-objdump -r > "$out/relocs.txt"
  xargs -a "$objects" llvm-nm --defined-only --extern-only --format=just-symbols 2>/dev/null | sort -u > "$out/defined.txt"
  {
    awk 'FNR == NR { if ($0 !~ /^#/ && NF) deny[$1] = 1; next } NF >= 3 && ($3 in deny) { print $3 }' \
      "$repo/port/sdk/runtime/host-deny-linux.txt" "$out/relocs.txt"
    grep -v 'ipc/server\.o$' "$out/host-objects.txt" \
      | xargs llvm-nm --undefined-only --format=just-symbols 2>/dev/null \
      | awk 'FNR == NR { if ($0 !~ /^#/ && NF) deny[$1] = 1; next } ($1 in deny) { print $1 }' \
          "$repo/port/sdk/runtime/host-deny-linux.txt" -
  } | sort -u | comm -23 - "$out/defined.txt" > "$out/denied.txt"
else
  { cat "$out/extra.txt"
    if [ -s "$out/subst.txt" ]; then
      awk -F'\t' 'FNR == NR { s[$1] = $2; next } ($0 in s) { print s[$0]; next } { print }' \
        "$out/subst.txt" "$build/stage1/objects-elf.txt"
    else
      cat "$build/stage1/objects-elf.txt"
    fi; } > "$out/objects-elf.txt"
  objects=$out/objects-elf.txt
  xargs -a "$objects" llvm-objdump -r > "$out/relocs.txt"
  xargs -a "$objects" llvm-nm --defined-only --extern-only --format=just-symbols 2>/dev/null | sort -u > "$out/defined.txt"
  awk 'FNR == NR { if ($0 !~ /^#/ && NF) deny[$1] = 1; next } NF >= 3 && ($3 in deny) { print $3 }' \
    "$repo/port/sdk/runtime/host-deny-linux.txt" "$out/relocs.txt" | sort -u | comm -23 - "$out/defined.txt" > "$out/denied.txt"
fi
if [ -s "$out/denied.txt" ]; then
  echo "probe64: denied host symbol(s) referenced without port definition:" >&2
  cat "$out/denied.txt" >&2
  exit 1
fi

# Provide the empty poison-table metadata required by port/sdk/runtime/stub_report.c and h3check.
cat > "$out/no_stubs.c" <<'EOF'
#include "runtime/port_runtime.h"
const port_poisoned_datum port_poison_table[1] = { { 0, 0, 0 } };
const __SIZE_TYPE__ port_poison_count = 0;
EOF
clang --target=x86_64-linux-gnu -c "$out/no_stubs.c" -I"$repo/port/sdk" -o "$out/stubs.o"
printf 'kind\tname\n' > "$out/stubs.tsv"

# Direct 0-filler, 0-stub final link.
"$app/build-bot-nav.sh" linux "$probe"
clang++ --target=x86_64-linux-gnu -fuse-ld=lld -pie -o "$probe/halo3_probe" @"$objects" "$out/stubs.o" \
  "${stdcxx[@]}" -L"$probe" -lh3botnav -Wl,-rpath,'$ORIGIN' -lpthread -lm -ldl \
  -Wl,--no-dependent-libraries,--wrap=main,--build-id="${PROBE64_BUILD_ID:-sha1}" \
  "${lto_link_flags[@]}" -Wl,--version-script="$out/hide.ver" -Wl,-Map="$out/halo3.map" > "$out/link.log" 2>&1 \
  || { tail -40 "$out/link.log"; exit 1; }
# The desktop prewarm probe and runtime both discover packaged keys beside the executable.
install -m644 "$repo"/port/packaging/android/assets/*pipeline_keys.v2.*.bin "$probe/"
echo "link_linux: $probe/halo3_probe (0 fillers, 0 stubs)"
