package com.railrush.game;
import android.app.Activity;import android.os.Bundle;import android.view.View;import android.view.WindowManager;import android.webkit.WebSettings;import android.webkit.WebView;
public class MainActivity extends Activity{
 protected void onCreate(Bundle b){super.onCreate(b);
  getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
  WebView w=new WebView(this);WebSettings s=w.getSettings();
  s.setJavaScriptEnabled(true);s.setDomStorageEnabled(true);s.setMediaPlaybackRequiresUserGesture(false);
  w.setOverScrollMode(View.OVER_SCROLL_NEVER);
  setContentView(w);w.loadUrl("file:///android_asset/index.html");
  getWindow().getDecorView().setSystemUiVisibility(View.SYSTEM_UI_FLAG_FULLSCREEN|View.SYSTEM_UI_FLAG_HIDE_NAVIGATION|View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY);
 }
}
