#!/usr/bin/env bash
# push_data.sh CONVERTED GAME - copies the data to the headset, about 22 GB. Install the app first: that makes its folder.
#   CONVERTED   what "tools/convert.py quest" and "tools/convert.py shaders" wrote: _data and shaders.leqspv
#   GAME        your copy of the PC game, for sourcedb
# ADB: adb with its options
set -eu
D=/sdcard/Android/data/com.leq.loneecho/files; ADB=${ADB:-adb}
{ (cd "$1" && find _data -type d); (cd "$2" && find sourcedb -type d); echo bin/win7; } | sed "s#^#mkdir -p $D/#" | $ADB shell sh -s   # adb cannot make folders there
$ADB push "$2/sourcedb" $D/ </dev/null
$ADB push "$1/_data" $D/ </dev/null
$ADB push "$1/shaders.leqspv" $D/ </dev/null
$ADB shell "cd $D && find _data bin sourcedb -type d -exec chmod 2777 {} +" </dev/null   # they belong to the shell user; the app must enter them
want=$(cd "$1" && find _data -type f | wc -l); have=$($ADB shell "cd $D && find _data -type f | wc -l" </dev/null | tr -d '\r ')
echo "$have of $want files"; [ "$have" = "$want" ]
