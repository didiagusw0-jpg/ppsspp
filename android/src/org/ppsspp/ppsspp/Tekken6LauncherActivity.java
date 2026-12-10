package org.ppsspp.ppsspp;

import android.app.Activity;
import android.content.Intent;
import android.content.SharedPreferences;
import android.net.Uri;
import android.os.Bundle;
import android.util.Log;

import androidx.annotation.Nullable;

import java.util.Locale;

/**
 * Tekken 6 Edition entry point.
 * Remembers a user-selected game document URI and opens it directly in PPSSPP.
 * The ISO/CSO remains external; no game data is bundled with the APK.
 */
public class Tekken6LauncherActivity extends Activity {
    private static final String TAG = "Tekken6Launcher";
    private static final int REQUEST_PICK_GAME = 6106;
    private static final String PREFS = "tekken6_launcher";
    private static final String KEY_GAME_URI = "game_uri";

    @Override
    protected void onCreate(@Nullable Bundle state) {
        super.onCreate(state);
        Uri saved = getSavedGameUri();
        if (saved != null && hasReadableGrant(saved)) {
            launchGame(saved);
        } else {
            pickGame();
        }
    }

    private Uri getSavedGameUri() {
        SharedPreferences prefs = getSharedPreferences(PREFS, MODE_PRIVATE);
        String value = prefs.getString(KEY_GAME_URI, null);
        if (value == null || value.isEmpty()) return null;
        try {
            return Uri.parse(value);
        } catch (Exception e) {
            Log.w(TAG, "Saved game URI is invalid", e);
            return null;
        }
    }

    private boolean hasReadableGrant(Uri uri) {
        try (android.os.ParcelFileDescriptor descriptor =
                     getContentResolver().openFileDescriptor(uri, "r")) {
            if (descriptor == null) {
                throw new java.io.IOException("Provider returned no file descriptor");
            }
            return true;
        } catch (Exception e) {
            Log.i(TAG, "Saved game is unavailable; requesting selection again", e);
            getSharedPreferences(PREFS, MODE_PRIVATE).edit().remove(KEY_GAME_URI).apply();
            return false;
        }
    }

    private void pickGame() {
        Intent picker = new Intent(Intent.ACTION_OPEN_DOCUMENT);
        picker.addCategory(Intent.CATEGORY_OPENABLE);
        picker.setType("*/*");
        picker.addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION | Intent.FLAG_GRANT_PERSISTABLE_URI_PERMISSION);
        try {
            startActivityForResult(picker, REQUEST_PICK_GAME);
        } catch (Exception e) {
            Log.e(TAG, "Unable to open Android document picker", e);
            finish();
        }
    }

    @Override
    protected void onActivityResult(int requestCode, int resultCode, Intent data) {
        super.onActivityResult(requestCode, resultCode, data);
        if (requestCode != REQUEST_PICK_GAME) return;
        if (resultCode != RESULT_OK || data == null || data.getData() == null) {
            finish();
            return;
        }

        Uri uri = data.getData();
        if (!isSupportedGameFile(uri)) {
            Log.w(TAG, "Selected file is not an ISO or CSO image");
            pickGame();
            return;
        }

        boolean persisted = false;
        try {
            int grantedFlags = data.getFlags() & Intent.FLAG_GRANT_READ_URI_PERMISSION;
            if (grantedFlags != 0) {
                getContentResolver().takePersistableUriPermission(uri, grantedFlags);
                persisted = true;
            }
        } catch (SecurityException e) {
            Log.w(TAG, "Provider did not grant persistent access; this selection will be used once", e);
        }

        // Do not remember a URI unless Android confirmed a persistent read grant.
        // A temporary grant is still forwarded to PpssppActivity for this launch.
        SharedPreferences.Editor editor = getSharedPreferences(PREFS, MODE_PRIVATE).edit();
        if (persisted) {
            editor.putString(KEY_GAME_URI, uri.toString());
        } else {
            editor.remove(KEY_GAME_URI);
        }
        editor.apply();
        launchGame(uri);
    }

    private boolean isSupportedGameFile(Uri uri) {
        String name = uri.getLastPathSegment();
        try (android.database.Cursor cursor = getContentResolver().query(uri,
                new String[]{android.provider.OpenableColumns.DISPLAY_NAME}, null, null, null)) {
            if (cursor != null && cursor.moveToFirst()) {
                int index = cursor.getColumnIndex(android.provider.OpenableColumns.DISPLAY_NAME);
                if (index >= 0) name = cursor.getString(index);
            }
        } catch (Exception e) {
            Log.w(TAG, "Could not read selected filename", e);
        }
        if (name == null) return false;
        String lower = name.toLowerCase(Locale.ROOT);
        return lower.endsWith(".iso") || lower.endsWith(".cso");
    }

    private void launchGame(Uri uri) {
        Intent game = new Intent(this, PpssppActivity.class);
        game.setData(uri);
        game.putExtra(PpssppActivity.SHORTCUT_EXTRA_KEY, uri.toString());
        game.addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION);
        game.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK | Intent.FLAG_ACTIVITY_CLEAR_TASK);
        startActivity(game);
        finish();
    }
}
