package com.decoded.nxkhil;

import android.app.Notification;
import android.app.NotificationChannel;
import android.app.NotificationManager;
import android.app.Service;
import android.content.Context;
import android.content.Intent;
import android.graphics.Color;
import android.graphics.PixelFormat;
import android.os.Build;
import android.os.IBinder;
import android.view.Gravity;
import android.view.MotionEvent;
import android.view.View;
import android.view.WindowManager;
import android.widget.Button;
import android.widget.LinearLayout;
import android.widget.TextView;
import android.widget.Toast;

/**
 * decoded nxkhil — floating overlay menu (TYPE_APPLICATION_OVERLAY).
 * Load this APK as a companion in the same virtual space / dual-app container
 * as Free Fire, or inject libdecoded_nxkhil.so into the game process.
 */
public class OverlayService extends Service {
    public static final String CHANNEL = "decoded_nxkhil";
    private WindowManager wm;
    private View menu;
    private boolean hs, loc;

    @Override public IBinder onBind(Intent intent) { return null; }

    @Override public void onCreate() {
        super.onCreate();
        startForegroundNotif();
        try {
            NativeBridge.start();
        } catch (Throwable t) {
            Toast.makeText(this, "native load failed: " + t.getMessage(), Toast.LENGTH_LONG).show();
        }
        showMenu();
    }

    @Override public void onDestroy() {
        if (menu != null && wm != null) {
            try { wm.removeView(menu); } catch (Exception ignored) {}
        }
        try { NativeBridge.stop(); } catch (Throwable ignored) {}
        super.onDestroy();
    }

    private void startForegroundNotif() {
        if (Build.VERSION.SDK_INT >= 26) {
            NotificationChannel ch = new NotificationChannel(CHANNEL, "decoded nxkhil",
                    NotificationManager.IMPORTANCE_LOW);
            ((NotificationManager) getSystemService(NOTIFICATION_SERVICE)).createNotificationChannel(ch);
            Notification n = new Notification.Builder(this, CHANNEL)
                    .setContentTitle("decoded nxkhil")
                    .setContentText("overlay running")
                    .setSmallIcon(android.R.drawable.ic_menu_compass)
                    .build();
            startForeground(1, n);
        }
    }

    private void showMenu() {
        wm = (WindowManager) getSystemService(WINDOW_SERVICE);
        int type = Build.VERSION.SDK_INT >= 26
                ? WindowManager.LayoutParams.TYPE_APPLICATION_OVERLAY
                : WindowManager.LayoutParams.TYPE_PHONE;

        WindowManager.LayoutParams lp = new WindowManager.LayoutParams(
                WindowManager.LayoutParams.WRAP_CONTENT,
                WindowManager.LayoutParams.WRAP_CONTENT,
                type,
                WindowManager.LayoutParams.FLAG_NOT_FOCUSABLE
                        | WindowManager.LayoutParams.FLAG_LAYOUT_IN_SCREEN,
                PixelFormat.TRANSLUCENT);
        lp.gravity = Gravity.TOP | Gravity.START;
        lp.x = 40; lp.y = 200;

        LinearLayout root = new LinearLayout(this);
        root.setOrientation(LinearLayout.VERTICAL);
        root.setPadding(24, 24, 24, 24);
        root.setBackgroundColor(Color.argb(210, 10, 10, 16));

        TextView title = new TextView(this);
        String brand = "decoded nxkhil";
        try { brand = NativeBridge.brand(); } catch (Throwable ignored) {}
        title.setText(brand + (NativeBridgeSafeOffsets() ? " [offsets OK]" : " [set offsets.h]"));
        title.setTextColor(Color.CYAN);
        title.setTextSize(16f);
        root.addView(title);

        Button bHs = new Button(this);
        bHs.setText("Headshot: OFF");
        bHs.setOnClickListener(v -> {
            hs = !hs;
            try { NativeBridge.setHeadshot(hs); } catch (Throwable ignored) {}
            bHs.setText(hs ? "Headshot: ON" : "Headshot: OFF");
        });
        root.addView(bHs);

        Button bLoc = new Button(this);
        bLoc.setText("Location: OFF");
        bLoc.setOnClickListener(v -> {
            loc = !loc;
            try { NativeBridge.setLocation(loc); } catch (Throwable ignored) {}
            bLoc.setText(loc ? "Location: ON" : "Location: OFF");
        });
        root.addView(bLoc);

        Button bFwd = new Button(this);
        bFwd.setText("Loc +Z");
        bFwd.setOnClickListener(v -> {
            try { NativeBridge.setLocationDelta(0, 0, 1.5f); } catch (Throwable ignored) {}
        });
        root.addView(bFwd);

        // drag handle
        title.setOnTouchListener(new View.OnTouchListener() {
            float ix, iy; int px, py;
            @Override public boolean onTouch(View v, MotionEvent e) {
                switch (e.getAction()) {
                    case MotionEvent.ACTION_DOWN:
                        ix = e.getRawX(); iy = e.getRawY(); px = lp.x; py = lp.y; return true;
                    case MotionEvent.ACTION_MOVE:
                        lp.x = px + (int) (e.getRawX() - ix);
                        lp.y = py + (int) (e.getRawY() - iy);
                        wm.updateViewLayout(menu, lp); return true;
                }
                return false;
            }
        });

        menu = root;
        wm.addView(menu, lp);
    }

    private boolean NativeBridgeSafeOffsets() {
        try { return NativeBridge.offsetsReady(); } catch (Throwable t) { return false; }
    }
}
