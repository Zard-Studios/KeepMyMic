// KeepMyMic - keep Bluetooth headsets (AirPods) from hijacking the Mac's microphone.
// Copyright (c) 2026 Zard Studios. MIT License.
//
// Sleeps until macOS changes the default input device. If the new one is Bluetooth,
// the last non-Bluetooth input you used is restored, so the AirPods keep high-quality
// audio output instead of dropping to the phone-call codec.

#include <CoreAudio/CoreAudio.h>
#include <CoreFoundation/CoreFoundation.h>
#include <dispatch/dispatch.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define VERSION "1.3.0"

static CFStringRef g_last_uid = NULL; // UID of the last non-Bluetooth input used

static const AudioObjectPropertyAddress kDefaultIn = {
    kAudioHardwarePropertyDefaultInputDevice, kAudioObjectPropertyScopeGlobal, kAudioObjectPropertyElementMain};

static int has_input(AudioDeviceID d) {
    AudioObjectPropertyAddress a = {kAudioDevicePropertyStreamConfiguration, kAudioObjectPropertyScopeInput, kAudioObjectPropertyElementMain};
    UInt32 size = 0;
    if (AudioObjectGetPropertyDataSize(d, &a, 0, NULL, &size) != noErr || size == 0) return 0;
    AudioBufferList *l = malloc(size);
    int ok = 0;
    if (l && AudioObjectGetPropertyData(d, &a, 0, NULL, &size, l) == noErr)
        for (UInt32 i = 0; i < l->mNumberBuffers; i++) if (l->mBuffers[i].mNumberChannels) ok = 1;
    free(l);
    return ok;
}

static UInt32 transport(AudioDeviceID d) {
    AudioObjectPropertyAddress a = {kAudioDevicePropertyTransportType, kAudioObjectPropertyScopeGlobal, kAudioObjectPropertyElementMain};
    UInt32 t = 0, size = sizeof t;
    AudioObjectGetPropertyData(d, &a, 0, NULL, &size, &t);
    return t;
}

static int is_bluetooth(AudioDeviceID d) {
    UInt32 t = transport(d);
    return t == kAudioDeviceTransportTypeBluetooth || t == kAudioDeviceTransportTypeBluetoothLE;
}

static CFStringRef copy_uid(AudioDeviceID d) {
    AudioObjectPropertyAddress a = {kAudioDevicePropertyDeviceUID, kAudioObjectPropertyScopeGlobal, kAudioObjectPropertyElementMain};
    CFStringRef s = NULL;
    UInt32 size = sizeof s;
    return AudioObjectGetPropertyData(d, &a, 0, NULL, &size, &s) == noErr ? s : NULL;
}

static AudioDeviceID from_uid(CFStringRef uid) {
    AudioObjectPropertyAddress a = {kAudioHardwarePropertyTranslateUIDToDevice, kAudioObjectPropertyScopeGlobal, kAudioObjectPropertyElementMain};
    AudioDeviceID d = kAudioObjectUnknown;
    UInt32 size = sizeof d;
    if (AudioObjectGetPropertyData(kAudioObjectSystemObject, &a, sizeof uid, &uid, &size, &d) != noErr) return kAudioObjectUnknown;
    return d;
}

static AudioDeviceID default_input(void) {
    AudioDeviceID d = kAudioObjectUnknown;
    UInt32 size = sizeof d;
    AudioObjectGetPropertyData(kAudioObjectSystemObject, &kDefaultIn, 0, NULL, &size, &d);
    return d;
}

static AudioDeviceID builtin_input(void) {
    AudioObjectPropertyAddress a = {kAudioHardwarePropertyDevices, kAudioObjectPropertyScopeGlobal, kAudioObjectPropertyElementMain};
    UInt32 size = 0;
    if (AudioObjectGetPropertyDataSize(kAudioObjectSystemObject, &a, 0, NULL, &size) != noErr) return kAudioObjectUnknown;
    AudioDeviceID *ids = malloc(size);
    AudioDeviceID found = kAudioObjectUnknown;
    if (ids && AudioObjectGetPropertyData(kAudioObjectSystemObject, &a, 0, NULL, &size, ids) == noErr)
        for (UInt32 i = 0; i < size / sizeof *ids && !found; i++)
            if (transport(ids[i]) == kAudioDeviceTransportTypeBuiltIn && has_input(ids[i])) found = ids[i];
    free(ids);
    return found;
}

static void remember(AudioDeviceID d) {
    CFStringRef uid = copy_uid(d);
    if (!uid) return;
    if (g_last_uid) CFRelease(g_last_uid);
    g_last_uid = uid;
}

static void set_default_input(AudioDeviceID d) {
    AudioObjectSetPropertyData(kAudioObjectSystemObject, &kDefaultIn, 0, NULL, sizeof d, &d);
}

static void device_name(AudioDeviceID d, char *buf, size_t n) {
    AudioObjectPropertyAddress a = {kAudioObjectPropertyName, kAudioObjectPropertyScopeGlobal, kAudioObjectPropertyElementMain};
    CFStringRef s = NULL;
    UInt32 size = sizeof s;
    buf[0] = 0;
    if (AudioObjectGetPropertyData(d, &a, 0, NULL, &size, &s) == noErr && s) {
        CFStringGetCString(s, buf, (CFIndex)n, kCFStringEncodingUTF8);
        CFRelease(s);
    }
}

static const char *transport_name(AudioDeviceID d) {
    switch (transport(d)) {
    case kAudioDeviceTransportTypeBuiltIn: return "built-in";
    case kAudioDeviceTransportTypeBluetooth:
    case kAudioDeviceTransportTypeBluetoothLE: return "bluetooth";
    case kAudioDeviceTransportTypeUSB: return "usb";
    case kAudioDeviceTransportTypeVirtual: return "virtual";
    case kAudioDeviceTransportTypeAggregate: return "aggregate";
    default: return "other";
    }
}

static void logf_(const char *what, AudioDeviceID from, AudioDeviceID to) {
    char a[256], b[256];
    device_name(from, a, sizeof a);
    device_name(to, b, sizeof b);
    printf("%s: \"%s\" -> \"%s\"\n", what, a, b);
    fflush(stdout);
}

static int doctor(void) {
    char name[256];
    printf("KeepMyMic %s\n\n", VERSION);

    printf("Service\n");
    fflush(stdout);
    if (system("pgrep -x keepmymic >/dev/null 2>&1 && echo '  running (a keepmymic process is active)' || echo '  NOT running -> run: keepmymic setup'") != 0) return 1;
    system("brew services list 2>/dev/null | grep keepmymic | sed 's/^/  brew: /'");

    printf("\nDefault input\n");
    AudioDeviceID cur = default_input();
    if (cur == kAudioObjectUnknown) printf("  none\n");
    else {
        device_name(cur, name, sizeof name);
        printf("  %s [%s]%s\n", name, transport_name(cur), is_bluetooth(cur) ? "  <- Bluetooth: KeepMyMic should be replacing this" : "");
    }

    printf("\nInput devices\n");
    AudioObjectPropertyAddress a = {kAudioHardwarePropertyDevices, kAudioObjectPropertyScopeGlobal, kAudioObjectPropertyElementMain};
    UInt32 size = 0;
    if (AudioObjectGetPropertyDataSize(kAudioObjectSystemObject, &a, 0, NULL, &size) == noErr) {
        AudioDeviceID *ids = malloc(size);
        if (ids && AudioObjectGetPropertyData(kAudioObjectSystemObject, &a, 0, NULL, &size, ids) == noErr)
            for (UInt32 i = 0; i < size / sizeof *ids; i++)
                if (has_input(ids[i])) {
                    device_name(ids[i], name, sizeof name);
                    printf("  %s [%s]%s\n", name, transport_name(ids[i]), ids[i] == cur ? " (default)" : "");
                }
        free(ids);
    }
    AudioDeviceID bi = builtin_input();
    if (bi == kAudioObjectUnknown) printf("  warning: no built-in input found (fallback unavailable)\n");

    printf("\nRecent log\n");
    fflush(stdout);
    system("f=\"$(brew --prefix 2>/dev/null)/var/log/keepmymic.log\"; [ -f \"$f\" ] && tail -n 15 \"$f\" | sed 's/^/  /' || echo '  (no log yet: it fills when KeepMyMic switches a microphone)'");
    return 0;
}

static void handle_change(void) {
    AudioDeviceID cur = default_input();
    if (cur == kAudioObjectUnknown) return;
    if (!is_bluetooth(cur)) { remember(cur); return; }

    AudioDeviceID target = g_last_uid ? from_uid(g_last_uid) : kAudioObjectUnknown;
    if (target == kAudioObjectUnknown || !has_input(target) || is_bluetooth(target)) target = builtin_input();
    if (target != kAudioObjectUnknown && target != cur) { set_default_input(target); logf_("restored input", cur, target); }
}

static OSStatus on_change(AudioObjectID o, UInt32 n, const AudioObjectPropertyAddress *a, void *ctx) {
    (void)o; (void)n; (void)a; (void)ctx;
    dispatch_async(dispatch_get_main_queue(), ^{ handle_change(); });
    return noErr;
}

int main(int argc, char **argv) {
    if (argc > 1 && !strcmp(argv[1], "--version")) { puts("keepmymic " VERSION); return 0; }
    if (argc > 1 && !strcmp(argv[1], "doctor")) return doctor();
    if (argc > 1 && !strcmp(argv[1], "logs")) {
        int f = argc > 2 && !strcmp(argv[2], "--follow");
        return system(f ? "tail -n 50 -f \"$(brew --prefix)/var/log/keepmymic.log\"" : "tail -n 50 \"$(brew --prefix)/var/log/keepmymic.log\"");
    }
    if (argc > 1 && !strcmp(argv[1], "update")) {
        return system(
            "was=0; pgrep -x keepmymic >/dev/null 2>&1 && was=1; "
            "git -C \"$(brew --repo zard-studios/tap)\" pull --ff-only -q || { echo 'keepmymic: could not refresh the tap'; exit 1; }; "
            "HOMEBREW_NO_AUTO_UPDATE=1 brew upgrade zard-studios/tap/keepmymic || exit 1; "
            "[ $was = 1 ] && brew services restart keepmymic; "
            "keepmymic --version") == 0 ? 0 : 1;
    }
    if (argc > 1 && !strcmp(argv[1], "setup")) { execlp("brew", "brew", "services", "start", "keepmymic", (char *)NULL); perror("keepmymic: cannot run brew"); return 1; }
    if (argc > 1 && !strcmp(argv[1], "stop")) { execlp("brew", "brew", "services", "stop", "keepmymic", (char *)NULL); perror("keepmymic: cannot run brew"); return 1; }
    if (argc > 1) { fputs("usage: keepmymic [setup | stop | update | doctor | logs [--follow] | --version]\n  setup   start KeepMyMic now and at every login\n  stop    stop it\n  update  upgrade KeepMyMic only and restart the service\n  doctor  check service, default input and devices\n  logs    show what KeepMyMic did (--follow for live)\nWith no arguments it runs in the foreground.\n", stderr); return 2; }

    handle_change();
    if (AudioObjectAddPropertyListener(kAudioObjectSystemObject, &kDefaultIn, on_change, NULL) != noErr) {
        fputs("keepmymic: cannot register CoreAudio listener\n", stderr);
        return 1;
    }
    dispatch_main();
}
