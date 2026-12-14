#!/usr/bin/env sh

make private || exit 1
BINS=$(find bin/private/ -name "test_*")

for p in $BINS
do
	"./$p"
done

make fclean 1>/dev/null 2>&1
