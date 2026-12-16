#!/bin/bash
# Builds a signed Orbitals.apk. Needs a JDK and the Ubuntu packages
# aapt, apksigner, zipalign, dalvik-exchange and android-sdk-platform-23.
set -e
cd "$(dirname "$0")"
AJ=${ANDROID_JAR:-/usr/lib/android-sdk/platforms/android-23/android.jar}
rm -rf build && mkdir -p build/gen build/classes
aapt package -f -m -J build/gen -M AndroidManifest.xml -S res -A assets -I "$AJ" -F build/unsigned.apk
javac -source 8 -target 8 -encoding UTF-8 -nowarn -bootclasspath "$AJ" -d build/classes src/com/orbitals/playtest/*.java build/gen/com/orbitals/playtest/R.java
dalvik-exchange --dex --output=build/classes.dex build/classes
(cd build && aapt add unsigned.apk classes.dex >/dev/null)
zipalign -f 4 build/unsigned.apk build/aligned.apk
apksigner sign --ks orbitals.keystore --ks-pass pass:orbitals --ks-key-alias orbitals --out Orbitals.apk build/aligned.apk
rm -f Orbitals.apk.idsig
apksigner verify Orbitals.apk && echo "Built Orbitals.apk"
