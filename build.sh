#!/bin/sh

cd "$(dirname "$0")"
if [ ! "$CC" ]; then
    CC=cc
fi

if [ $SANITIZE ]; then
    CFLAGS="${CFLAGS} -fsanitize=address,undefined -g"
    LDFLAGS="${LDFLAGS} -fsanitize=address,undefined"
fi

CFLAGS="${CFLAGS} -Icommon -std=c23 -Wall -Wextra -Wpedantic"

for cfile in $(find . -name '*.c'); do
    ofile=${cfile%.c}.o
    make CFLAGS="$CFLAGS" -B $ofile &
done
wait

ar rcs common/libcommon.a common/*.o
echo Built libcommon
LDFLAGS="${LDFLAGS} -Lcommon -lcommon"

DAYS=$(find . -maxdepth 1 -name 'day??')
for day in $DAYS; do
    day=$(basename $day)
    echo $CC $day/*.o -o $day/$day.bin $LDFLAGS
    $CC $day/*.o -o $day/$day.bin $LDFLAGS &
done
wait

echo All done!
