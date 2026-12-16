package com.orbitals.playtest;

import android.app.Activity;
import android.os.Bundle;
import android.webkit.WebSettings;
import android.webkit.WebView;
import android.webkit.WebViewClient;

import java.io.ByteArrayOutputStream;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.InputStream;
import java.net.HttpURLConnection;
import java.net.URL;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

/**
 * Shows the game page. The page ships inside the APK, and the app also
 * downloads newer versions of it from GitHub, so game updates need no new APK.
 * A page version is the number in <meta name="content-version" content="N">;
 * the highest version available (bundled or downloaded) is shown.
 */
public class MainActivity extends Activity {
    // The GitHub API serves the newest file right away. raw.githubusercontent.com is a
    // cache that can lag several minutes, so it is only the fallback.
    static final String API_URL =
        "https://api.github.com/repos/padawinz-png/orbitals/contents/assets/index.html?ref=main";
    static final String CONTENT_URL =
        "https://raw.githubusercontent.com/padawinz-png/orbitals/main/assets/index.html";
    static final String SHA_URL = "https://api.github.com/repos/padawinz-png/orbitals/commits/main";
    static final String APK_URL =
        "https://github.com/padawinz-png/orbitals/raw/main/Orbitals.apk";
    static final String BASE_URL = "file:///android_asset/";
    static final Pattern VERSION = Pattern.compile("name=\"content-version\"\\s+content=\"(\\d+)\"");
    static final Pattern MIN_APP = Pattern.compile("name=\"min-app-version\"\\s+content=\"(\\d+)\"");

    private WebView web;
    private File cacheFile;
    private volatile int shownVersion;

    @Override protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        cacheFile = new File(getFilesDir(), "index.html");
        web = new WebView(this);
        web.setBackgroundColor(0xFF101B33);
        WebSettings s = web.getSettings();
        s.setJavaScriptEnabled(true);
        s.setDomStorageEnabled(true);
        web.addJavascriptInterface(new Bridge(this), "Android");
        web.setWebViewClient(new WebViewClient() {
            @Override public void onPageFinished(WebView view, String url) { checkForUpdate(); }
        });
        setContentView(web);
        showBest();
    }

    /** A short, light buzz of the vibration motor (finger feedback for a move). Uses the Vibrator directly,
     *  so it works even when the phone's own "touch vibration" setting is off. */
    void tick() {
        try {
            android.os.Vibrator v = (android.os.Vibrator) getSystemService(VIBRATOR_SERVICE);
            if (v == null || !v.hasVibrator()) return;
            if (android.os.Build.VERSION.SDK_INT >= 26) {
                // VibrationEffect.createOneShot(18 ms, amplitude 90), by reflection: the build uses the API 23 SDK
                Class<?> ve = Class.forName("android.os.VibrationEffect");
                Object effect = ve.getMethod("createOneShot", long.class, int.class).invoke(null, 18L, 90);
                v.getClass().getMethod("vibrate", ve).invoke(v, effect);
            } else
                v.vibrate(18);
        } catch (Exception ignored) { }
    }

    /** Loads whichever page is newest: the one in the APK or the downloaded one. */
    void showBest() {
        String html = readAsset();
        String cached = readFile(cacheFile);
        if (cached != null && version(cached) > version(html) && appVersion() >= minApp(cached)) html = cached;
        shownVersion = version(html);
        web.loadDataWithBaseURL(BASE_URL, html, "text/html", "utf-8", null);
    }

    private void js(final String code) {
        runOnUiThread(new Runnable() { public void run() { web.evaluateJavascript(code, null); } });
    }

    private void checkForUpdate() { checkForUpdate(false); }

    /** Looks for a newer page. With report, tells the page the result via onUpdateResult. */
    void checkForUpdate(final boolean report) {
        new Thread(new Runnable() { public void run() {
            try {
                String remote = fetchPage();
                int v = version(remote);
                if (v <= shownVersion || !remote.contains("</html>")) {
                    if (report) js("window.onUpdateResult&&onUpdateResult('none'," + v + ")");
                    return;
                }
                if (minApp(remote) > appVersion()) { js("window.onApkUpdate&&onApkUpdate()"); return; }
                String cached = readFile(cacheFile);
                if (cached == null || version(cached) < v) {
                    FileOutputStream out = new FileOutputStream(cacheFile);
                    try { out.write(remote.getBytes("UTF-8")); } finally { out.close(); }
                }
                js("window.onUpdateReady&&onUpdateReady()");
            } catch (Exception e) {
                // Offline or GitHub unreachable: keep showing what we have.
                if (report) js("window.onUpdateResult&&onUpdateResult('error',0)");
            }
        }}).start();
    }

    private static String fetchPage() throws Exception {
        try {
            return download(API_URL, "application/vnd.github.raw");
        } catch (Exception e) {
            return download(CONTENT_URL + "?t=" + System.currentTimeMillis(), null);
        }
    }

    /** Link to the APK in the newest commit, so the browser can't hand out a stale cached copy. */
    String latestApkUrl() {
        try {
            String sha = download(SHA_URL, "application/vnd.github.sha").trim();
            if (sha.matches("[0-9a-f]{40}"))
                return "https://github.com/padawinz-png/orbitals/raw/" + sha + "/Orbitals.apk";
        } catch (Exception ignored) { }
        return APK_URL;
    }

    int appVersion() {
        try { return getPackageManager().getPackageInfo(getPackageName(), 0).versionCode; }
        catch (Exception e) { return 0; }
    }

    static int version(String html) { return num(VERSION, html); }
    static int minApp(String html) { return num(MIN_APP, html); }
    static int num(Pattern p, String html) {
        if (html == null) return 0;
        Matcher m = p.matcher(html);
        return m.find() ? Integer.parseInt(m.group(1)) : 0;
    }

    private String readAsset() {
        try { return readAll(getAssets().open("index.html")); }
        catch (Exception e) { return "<html><body>Error</body></html>"; }
    }

    private static String readFile(File f) {
        if (!f.exists()) return null;
        try { return readAll(new FileInputStream(f)); } catch (Exception e) { return null; }
    }

    private static String download(String url, String accept) throws Exception {
        HttpURLConnection c = (HttpURLConnection) new URL(url).openConnection();
        if (accept != null) c.setRequestProperty("Accept", accept);
        c.setRequestProperty("User-Agent", "orbitals-app");
        c.setConnectTimeout(8000);
        c.setReadTimeout(15000);
        c.setUseCaches(false);
        try {
            if (c.getResponseCode() != 200) throw new Exception("HTTP " + c.getResponseCode());
            return readAll(c.getInputStream());
        } finally { c.disconnect(); }
    }

    private static String readAll(InputStream in) throws Exception {
        try {
            ByteArrayOutputStream out = new ByteArrayOutputStream();
            byte[] buf = new byte[8192];
            int n;
            while ((n = in.read(buf)) > 0) out.write(buf, 0, n);
            return new String(out.toByteArray(), "UTF-8");
        } finally { in.close(); }
    }
}
