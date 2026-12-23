# Kodi FEL for Fire TV Cube 3 and onn 4K Pro (2nd gen)

**Experimental software. Use at your own risk.**

**Kodi FEL 22.0 RC2 experimental.4** supports the **Fire TV Cube 3 (Gazelle)** and
**onn 4K Pro (2nd gen, jarvis2)**. This Piers fork installs alongside official Kodi
as **Kodi FEL** (`org.xbmc.kodi.fel`) with its own settings and app storage. Other devices show an unsupported-device warning and exit.

Built on [Kodi](https://github.com/xbmc/xbmc) and
[djnice’s Android FEL work](https://github.com/djnice/vlc-fel-android), adapted
for Gazelle in [our VLC FEL fork](https://github.com/signde/vlc-fel-android).
Kodi decodes the base layer; `libdvfelplay` decodes the enhancement layer and
feeds the hardware Dolby Vision composer.

## Requirements

Use the same APK on both devices. For the onn module and output settings,
see [onn 4K Pro (2nd gen)](#onn-4k-pro-2nd-gen).

### Fire TV Cube 3

- Rooted Cube 3 with a [supported Fire OS build](https://github.com/signde/firetv-passthrough#supported-firmware). Find your build number in the table and check that the FEL column says **Yes**.
- [Fire TV AV](https://github.com/signde/firetv-passthrough/releases) Magisk module with FEL enabled. Use v0.2.8 or later for the Dolby Digital and Dolby Digital Plus sync fix.
- Dolby Vision display and unencrypted Profile 7 FEL media.

## Installation

If another Kodi FEL build uses the same package ID with a different signing key,
back up your settings before uninstalling it. Existing users of this fork can update in place.

Install the Kodi FEL APK directly; official Kodi can remain installed. To reuse
your existing setup, back it up from official Kodi and restore it in Kodi FEL.

Install Kodi FEL and the module in either order. Reboot after installing the
Magisk module; installing Kodi afterward needs no additional reboot.
Keep MediaCodec Surface hardware acceleration enabled. Kodi FEL uses Kodi’s
standard audio engine. The player itself does not install kernel modules.

## onn 4K Pro (2nd gen)

Thanks to [kushmint](https://github.com/kushmint) for the onn port and Magisk module.

- Install [ONN 4K Dolby Vision FEL](https://github.com/kushmint/ONN4k-Dolby-Vision-FEL/releases)
  on a rooted **jarvis2** and reboot. The minimum version is v2026.11.26.10.
  We tested [v2026.12.23.1](https://github.com/kushmint/ONN4k-Dolby-Vision-FEL/releases/tag/v2026.12.23.1)
  and recommend that version or newer for the 60 Hz and output switching fixes.
  Fire TV AV and its picture settings are for the Cube only.
- The module selects Dolby Vision for a Dolby Vision display. On a compatible HDR10
  display that accepts 12-bit 4:2:2, it can send low-latency Dolby Vision signaled as HDR10.
- If the module reports **Off**, Kodi skips FEL. For Profile 7 with an HDR10 base layer,
  Kodi uses the base layer on an HDR10 display. On the Dolby Vision path, Kodi converts
  Profile 7 to 8.1 if FEL is unavailable.
- **Refresh rate:** FEL at 23.976/24 Hz needs `debug.sf.early_gl_phase_offset_ns` at 4 ms or
  more, which the module sets at boot since v2026.11.20.15. With an older module Kodi keeps the
  current refresh rate during FEL playback instead of losing about a third of the frames.

## 4K chroma settings

On a Cube 3 with [Fire TV AV v0.2.11 or later](https://github.com/signde/firetv-passthrough#4k-chroma-settings), open **Picture filters**, enable the options you want and reboot the Cube. Both are off by default.

- **Vertical chroma position** follows the placement specified in the video, including the enhancement layer during Dolby Vision FEL playback.
- **Bypass deinterlacing for 4K** preserves fine color detail in progressive SDR and HDR10. It also skips the deinterlacer’s noise reduction and deblocking. Dolby Vision already bypasses this stage.

These options require MediaCodec Surface playback of compatible, unencrypted 4K AVC or HEVC video on the Cube. Playback continues normally if the module doesn’t provide the chroma helper.

## Audio setup

Under **Settings → System → Audio → Passthrough output device**, select
**AudioTrack (IEC), Kodi IEC packer**. Enable passthrough and select only the
formats your receiver supports.

On the Cube with Fire TV AV v0.2.8 or later, keep audio delay supervision enabled. The
module corrects the playback position Fire OS reports for Dolby Digital and
Dolby Digital Plus. This helps Kodi stay in sync after a seek or pause without
reopening the audio output. The correction leaves DTS, DTS-HD and TrueHD
unchanged. You can use it with your existing Kodi FEL installation.

For Cube 3 audio, create or update
`/sdcard/Android/data/org.xbmc.kodi.fel/files/.kodi/userdata/advancedsettings.xml`:

```xml
<advancedsettings>
  <audio>
    <superviseaudiodelay>true</superviseaudiodelay>
    <allowmultichannelfloat>true</allowmultichannelfloat>
  </audio>
</advancedsettings>
```

If the file exists, merge these entries into its `<audio>` section and keep
your other settings. Fully exit and restart Kodi FEL. Multichannel float
enables higher-precision PCM output. After restoring a backup, recheck the
passthrough device and supported formats.

## Playback checks

| Path | Result |
| --- | --- |
| P7 FEL on jarvis2 | Hardware layer pairing and seeking verified at 23.976 and 24 fps |
| P7 FEL, 24 fps | ✅ Picture, audio, pause/resume and seeking on PS7702.4965N and PS7717.5741N |
| P7 FEL, 25 fps over SMB | ✅ TrueHD, pause/resume and seeking on PS7717 |
| P7 MEL | ✅ Normal DV fallback, TrueHD and seeking on PS7717 |
| P5 / P8 | ✅ Normal DV path on PS7717; use the audio settings above |
| 4K60 FEL | ⚠️ Plays, but presentation drops frames |
| Unsupported Android device | ✅ Warning on launcher and external-player entry |

A Dolby Vision signal alone does not prove FEL composition. The FEL diagnostic
was also visually checked on the Cube. MEL and Profile 8 play without the FEL composer.

## Known issues

- **Unsupported test clip:** `DV FEL All Layers Test (Woman at 80s).mkv`
  (the rainbow pinwheel) has mismatched base/enhancement-layer GOPs and picture
  ordering, contrary to [Profile 7's layer-alignment requirement](https://ott.dolby.com/OnDelKits/Dolby_Vision_Online_Delivery_Kit/v1/Documentation/Specs/Visio_Profiles/help_files/topics/c_notes_profile_public.html).
  It is not supported and should not be used to judge FEL playback of normal movies.
- **4K60 FEL:** frame pacing remains experimental. Deferred.
- **Seeking:** recoverable MediaCodec buffer-release warnings remain.
- **PCM to compressed audio:** a transition stall also reproduced without our
  modules. Deferred.
- **Alexa during TrueHD:** not qualified; the module fixes the ordinary TrueHD
  microphone error storm, but Alexa interaction remains deferred.

## Player Process Info

Includes **signde PPI (Kodi FEL)** in its classic layout. Enable it under
**Add-ons → My add-ons** if prompted. In **Keymap Editor**, choose
**Edit → Global → Add-ons → Launch signde PPI (Kodi FEL)**, assign a remote
button and save. Alternatively, bind a button to
`RunScript(script.signde.tinyppi)` to toggle it during playback, or launch it from
Programs. It shows source HDR/DV details, FEL pipeline status, audio output,
bitrates, player queues and Kodi CPU usage (percentage of total CPU capacity).
HDR10 and Dolby Vision metadata is read from the source stream; sampled RPU values
can lead the displayed frame. Speaker graphics and CoreELEC VS10 controls are disabled.
Fields not exposed by Fire OS or Kodi show N/A. HDMI driver telemetry may be blocked
by Android permissions; the overlay does not request root or change output modes.
