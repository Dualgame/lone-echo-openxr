#!/usr/bin/env bash
# apk.sh - packs the built libraries into build/quest/game/loneecho.apk, signed with a key that it makes once in build/quest. There is no game data in it: push_data.sh.
#   ANDROID_NDK   the NDK r26d          ANDROID_TOOLS  folder with aapt2, zipalign and lib/apksigner.jar (build-tools)
#   ANDROID_JAR   android.jar of API 32
set -e
R=$(cd "$(dirname "$0")/../.." && pwd); Q=$R/build/quest; O=${LEQ_OUT:-$Q/game${LEQ_VK:+-vk}}; S=${LEQ_SDK:-$Q/sdk}; T=${ANDROID_TOOLS:?}; W=$O/apk; mkdir -p "$Q"
STRIP=${ANDROID_NDK:?}/toolchains/llvm/prebuilt/linux-x86_64/bin/llvm-strip
rm -rf "$W"; mkdir -p "$W/lib/arm64-v8a"
for f in "$O/libloneecho.so" "$S"/lib/*.so; do "$STRIP" --strip-debug -o "$W/lib/arm64-v8a/$(basename "$f")" "$f"; done
"$T/aapt2" link -o "$W/base.apk" -I "${ANDROID_JAR:?}" --manifest "$R/port/android/AndroidManifest.xml"
(cd "$W" && python3 -c "
import glob, zipfile
z = zipfile.ZipFile('base.apk', 'a', zipfile.ZIP_DEFLATED)
for f in sorted(glob.glob('lib/*/*.so')): z.write(f)")
"$T/zipalign" -f 4 "$W/base.apk" "$W/aligned.apk"
K=$Q/my.keystore
[ -f "$K" ] || keytool -genkeypair -keystore "$K" -storepass android -keypass android -alias leq -keyalg RSA -keysize 2048 -validity 10000 -dname "CN=leq"
java -jar "$T/lib/apksigner.jar" sign --ks "$K" --ks-pass pass:android --key-pass pass:android --out "$O/loneecho.apk" "$W/aligned.apk"
ls -l "$O/loneecho.apk"
