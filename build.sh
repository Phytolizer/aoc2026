#!/bin/sh

echorun() {
    echo "$@"
    "$@"
}

cd "$(dirname "$0")" || exit
if [ ! "$CC" ]; then
    CC=cc
fi

if [ "$SANITIZE" ]; then
    CFLAGS="${CFLAGS} -fsanitize=address,undefined -g"
    LDFLAGS="${LDFLAGS} -fsanitize=address,undefined"
fi

CFLAGS="${CFLAGS} -Icommon -std=c23 -Wall -Wextra -Wpedantic"
LDFLAGS="${LDFLAGS} -Lcommon -lcommon"

export CC CFLAGS LDFLAGS

for cfile in $(find . -name '*.c'); do
    ofile=${cfile%.c}.o
    echorun "$CC" "$CFLAGS" -c -o "$ofile" "$cfile" &
done
wait

echorun ar rcs common/libcommon.a common/*.o

DAYS=$(find . -maxdepth 1 -name 'day??')
for day in $DAYS; do
    day=$(basename "$day")
    echorun "$CC" "$day"/*.o -o "$day"/"$day".bin "$LDFLAGS" &
done
wait

echo All done!
