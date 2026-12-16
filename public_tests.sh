#!/bin/bash

RED=$'\033[31m'
GREEN=$'\033[32m'
RESET_COLOR=$'\033[0m'

print()
{
	local col=$RED
	[ "$4" = "OK" ] && col="$GREEN"
	printf " %-40s%s%3s / %-3s%s %s%s%s\n" "$1" "$col" "$2" "$3" "$RESET_COLOR" "$col" "$4" "$RESET_COLOR"
}

TESTER_DIR=$(cd "$(dirname "$0")" && pwd)
TESTER_NAME=$(basename "$TESTER_DIR")
GITIGNORE="$TESTER_DIR/../.gitignore"

if ! grep -qxF "$TESTER_NAME" "$GITIGNORE" 2>/dev/null; then
	if [ -s "$GITIGNORE" ] && [ -n "$(tail -c 1 "$GITIGNORE")" ]; then
		echo >> "$GITIGNORE"
	fi
	echo "$TESTER_NAME" >> "$GITIGNORE"
fi

clear
bash new_panda.sh
clear

make 1>/dev/null 2>&1  || exit 1
BINS=$(find bin/public/ -name "test_*")

printf "\Mandatory tests:\n"

for p in $BINS
do
	"./$p"
done

printf "\nDoing valgrind checks:\n"
for p in $BINS
do
	valgrind -q --leak-check=full --errors-for-leak-kinds=all --error-exitcode=42 "$p" 1>/dev/null 2>&1
	RET=$?
	print "$p" "$(if [ "$RET" = "42" ]; then echo "0"; else echo "1"; fi)" "?" "$(if [ ! "$RET" = "42" ]; then echo "OK"; else echo "FAILED"; fi)"
done

make fclean 1>/dev/null 2>&1

printf "\nDo you want to run the bonus tests?"
read -rp "[y/n] " answer
if [ "$answer" = "y" ]; then
	bash bonus_tests.sh
fi

printf "\nDo you want to run additional tests from Tripouille (mandatory)?"
read -rp "[y/n] " answer
if [ "$answer" = "y" ]; then
	if [ ! -d "../tripouille" ]; then
		git clone https://github.com/Tripouille/printfTester.git ../tripouille
	fi
	make -C "../tripouille" m
	grep -qx "tripouille" "../.gitignore" || echo "tripouille" >> "../.gitignore"
fi

printf "\nDo you want to run bonus test from Tripouille?"
read -rp "[y/n] " answer
if [ "$answer" = "y" ]; then
	make -C "../tripouille" b
fi
