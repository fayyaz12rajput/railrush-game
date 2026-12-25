#!/bin/bash
# RailRush Android build (no Gradle): javac + d8 + aapt2 + zipalign + apksigner + bundletool
set -e
cd "$(dirname "$0")"
export JAVA_HOME="$HOME/workspace/tools/jdkfull"
export PATH="$JAVA_HOME/bin:$PATH"
BT="$HOME/workspace/tools/android-15"
AJAR="$HOME/workspace/tools/android-35/android.jar"
BUNDLETOOL="$HOME/workspace/aab/patch33/bundletool-all-1.18.1.jar"
PASS=$(cat signing/keystore-password.txt)
rm -rf build-v2 && mkdir -p build-v2/classes build-v2/dex build-v2/module/dex build-v2/module/assets build-v2/module/manifest
javac -source 8 -target 8 -cp "$AJAR" -d build-v2/classes $(find app/src -name '*.java')
"$BT/d8" --lib "$AJAR" --output build-v2/dex $(find build-v2/classes -name '*.class')
# APK
"$BT/aapt2" link -o build-v2/unsigned.apk -I "$AJAR" --manifest app/AndroidManifest.xml -A app/assets \
  --min-sdk-version 24 --target-sdk-version 35 --version-code 3 --version-name 2.0
cd build-v2/dex && zip -q ../unsigned.apk classes.dex && cd ../..
"$BT/zipalign" -f 4 build-v2/unsigned.apk build-v2/aligned.apk
"$BT/apksigner" sign --ks signing/railrush-release.jks --ks-pass "pass:$PASS" --key-pass "pass:$PASS" \
  --out RailRush-v2.0.apk build-v2/aligned.apk
# AAB (proto manifest module for bundletool)
"$BT/aapt2" link --proto-format -o build-v2/module.apk -I "$AJAR" --manifest app/AndroidManifest.xml \
  --min-sdk-version 24 --target-sdk-version 35 --version-code 3 --version-name 2.0
cd build-v2 && unzip -o -q module.apk AndroidManifest.xml -d module/manifest && cd ..
cp build-v2/dex/classes.dex build-v2/module/dex/
cp app/assets/* build-v2/module/assets/
cat > build-v2/module/BundleConfig.pb.json <<'JSON'
{"bundletool":{"version":"1.18.1"}}
JSON
# bundletool wants BundleConfig.pb (proto); generate via build-bundle default if absent:
rm build-v2/module/BundleConfig.pb.json
(cd build-v2/module && zip -q -r ../base.zip manifest dex assets)
java -jar "$BUNDLETOOL" build-bundle --modules=build-v2/base.zip --output=build-v2/unsigned.aab --overwrite
# sign AAB with jarsigner (same keystore)
cp build-v2/unsigned.aab RailRush-v2.0.aab
jarsigner -keystore signing/railrush-release.jks -storepass "$PASS" -keypass "$PASS" \
  -sigalg SHA256withRSA -digestalg SHA-256 RailRush-v2.0.aab railrush 2>/dev/null || \
jarsigner -keystore signing/railrush-release.jks -storepass "$PASS" -keypass "$PASS" \
  -sigalg SHA256withRSA -digestalg SHA-256 RailRush-v2.0.aab $(keytool -list -keystore signing/railrush-release.jks -storepass "$PASS" | awk -F, '/PrivateKeyEntry/{print $1; exit}')
echo "=== APK ==="; "$BT/apksigner" verify --print-certs RailRush-v2.0.apk | head -3
echo "=== AAB ==="; jarsigner -verify RailRush-v2.0.aab | head -3
ls -lh RailRush-v2.0.apk RailRush-v2.0.aab
