package com.orbitals.playtest;

import android.content.Intent;
import android.net.Uri;
import android.webkit.JavascriptInterface;

/** Functions the page can call as window.Android.*. */
public class Bridge {
    private final MainActivity activity;
    Bridge(MainActivity activity) { this.activity = activity; }

    /** Shows the newest downloaded page. */
    @JavascriptInterface public void reload() {
        activity.runOnUiThread(new Runnable() { public void run() { activity.showBest(); } });
    }

    /** Opens the newest APK in the browser, for updates that need a new app. */
    @JavascriptInterface public void openApkDownload() {
        new Thread(new Runnable() { public void run() {
            final String url = activity.latestApkUrl();
            activity.runOnUiThread(new Runnable() { public void run() {
                activity.startActivity(new Intent(Intent.ACTION_VIEW, Uri.parse(url)));
            } });
        } }).start();
    }

    /** Checks for a newer page now; the answer comes back as onUpdateResult(status, version). */
    @JavascriptInterface public void checkNow() { activity.checkForUpdate(true); }

    @JavascriptInterface public int apkVersion() { return activity.appVersion(); }

    /** A short, light tap of the vibration motor (finger feedback for a move). Needs no permission. */
    @JavascriptInterface public void haptic() {
        activity.runOnUiThread(new Runnable() { public void run() { activity.tick(); } });
    }
}
