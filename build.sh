#!/bin/sh

DAYS=$(find . -maxdepth 1 -name 'day??')

CFLAGS="${CFLAGS} -Icommon"

for cfile in $(find . -name '*.c'); do
    ofile=${cfile%.c}.o
    make CFLAGS="$CFLAGS" -B $ofile
done

ar rcs common/libcommon.a common/*.o
echo Built libcommon

LDFLAGS="${LDFLAGS} -Lcommon -lcommon"
for day in $DAYS; do
    day=$(basename $day)
    echo cc $LDFLAGS $day/*.o -o $day/$day.bin
    cc $day/*.o -o $day/$day.bin $LDFLAGS
done

echo All done!
