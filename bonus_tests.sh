#!/usr/bin/env sh

make bonus 1>/dev/null 2>&1 || exit 1
BINS=$(find bin/bonus/ -name "test_*")

for p in $BINS
do
	"./$p"
done

make fclean 1>/dev/null 2>&1
