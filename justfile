# --- settings ---

name := "dynarr"
std  := "c11"
cc   := "gcc"

# --- directories ---

src_dir   := "src"
inc_dir   := "include"
lib_dir   := "lib"
test_dir  := "tests"
build_dir := ".build"

# --- platform ---

so_ext   := if os() == "macos" { "dylib" } else { "so" }
so_flags := if os() == "macos" { "-dynamiclib" } else { "-shared" }

# --- cflags ---

warn := "-Wall -Wextra -Wfloat-equal -Wundef -Wshadow -Wpointer-arith -Wwrite-strings -Wswitch-default -Wconversion -Wunreachable-code -pedantic"
base := "-std=" + std + " " + warn + " -I" + inc_dir
san  := "-fsanitize=address,undefined"

# Static:  put .a files in lib/static/ and append  -L lib/static  -lfoo
# Dynamic: put .so files in lib/dynamic/ and append  -L lib/dynamic -lbar
lnk := "-L" + lib_dir + "/static -L" + lib_dir + "/dynamic -lm"

# --- build ---

# Build both static and dynamic libraries (default)
build: static dynamic

[group('build')]
static:
	#!/usr/bin/env bash
	set -euo pipefail
	mkdir -p {{build_dir}}
	objs=()
	for f in $(find {{src_dir}} -name '*.c'); do
		obj="{{build_dir}}/$(basename "$f" .c).o"
		{{cc}} {{base}} -O2 -DNDEBUG -fPIC -c "$f" -o "$obj"
		objs+=("$obj")
	done
	ar rcs {{build_dir}}/lib{{name}}.a "${objs[@]}"
	echo "Built: {{build_dir}}/lib{{name}}.a"

[group('build')]
dynamic:
	#!/usr/bin/env bash
	set -euo pipefail
	mkdir -p {{build_dir}}
	objs=()
	for f in $(find {{src_dir}} -name '*.c'); do
		obj="{{build_dir}}/$(basename "$f" .c).o"
		{{cc}} {{base}} -O2 -DNDEBUG -fPIC -c "$f" -o "$obj"
		objs+=("$obj")
	done
	{{cc}} {{so_flags}} -o {{build_dir}}/lib{{name}}.{{so_ext}} "${objs[@]}" {{lnk}}
	echo "Built: {{build_dir}}/lib{{name}}.{{so_ext}}"

# --- checks ---

[group('check')]
test:
	#!/usr/bin/env bash
	set -euo pipefail
	mkdir -p {{build_dir}}/tests
	srcs=$(find {{src_dir}} -name '*.c' | tr '\n' ' ')
	failed=0
	for f in $(find {{test_dir}} -name 'test_*.c'); do
		tname=$(basename "$f" .c)
		printf '  %-30s' "$tname"
		{{cc}} {{base}} -I{{test_dir}} -g -O1 {{san}} "$f" $srcs {{lnk}} \
			-o {{build_dir}}/tests/"$tname"
		if {{build_dir}}/tests/"$tname"; then
			printf 'ok\n'
		else
			printf 'FAILED\n'
			failed=$((failed + 1))
		fi
	done
	[ $failed -eq 0 ] || { echo "$failed test(s) failed"; exit 1; }

# Run tests under Valgrind (Linux only)
[group('check')]
valgrind:
	#!/usr/bin/env bash
	set -euo pipefail
	mkdir -p {{build_dir}}/tests
	srcs=$(find {{src_dir}} -name '*.c' | tr '\n' ' ')
	for f in $(find {{test_dir}} -name 'test_*.c'); do
		tname=$(basename "$f" .c)
		echo "==> valgrind: $tname"
		{{cc}} {{base}} -I{{test_dir}} -g -O0 "$f" $srcs {{lnk}} \
			-o {{build_dir}}/tests/"$tname"-vg
		valgrind --leak-check=full --show-leak-kinds=all \
			--track-origins=yes --error-exitcode=1 \
			{{build_dir}}/tests/"$tname"-vg
	done

[group('check')]
cppcheck:
	cppcheck --enable=all --std={{std}} --inconclusive --error-exitcode=1 \
		-I {{inc_dir}} {{src_dir}}/

# --- formatting ---

[group('fmt')]
fmt:
	find {{src_dir}} {{inc_dir}} -name '*.[ch]' | xargs clang-format -i

[group('fmt')]
fmt-check:
	find {{src_dir}} {{inc_dir}} -name '*.[ch]' | xargs clang-format --dry-run --Werror

# --- miscellaneous ---

# Generate compile_commands.json for clangd (requires bear)
compile-commands:
	bear -- just build

clean:
	rm -rf {{build_dir}}
