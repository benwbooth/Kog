#ifndef KOG_DECODERS_H
#define KOG_DECODERS_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Initialize engine & probe dynamic libraries (PipeWire/Pulse, libgme, libopenmpt, libarchive). */
int32_t kog_dec_init(void);
void    kog_dec_shutdown(void);

/* Returns comma-separated list of available decoder engines. */
const char *kog_dec_list_decoders(void);

/* Returns 1 if libkog_decoders handles this path (including archive paths "arc :: member"). */
int32_t kog_dec_can_handle(const char *path);

/* Configure 10-band EQ from CSV string e.g. "2,1,0,-1,0,2,4,5,4,3" (dB in -12..+12). */
void    kog_dec_set_eq_str(int32_t eq_enabled, const char *bands_csv);
void    kog_dec_set_eq_bands(int32_t eq_enabled, const int32_t *bands_10);

/* Start playback in dedicated background pthread (zero fork, zero zombies).
 * Returns 1 on successful decoder open & stream start, 0 on error (check kog_dec_last_error()). */
int32_t kog_dec_play(const char *path,
                     int64_t start_ms,
                     int32_t vol_pct,
                     int32_t muted,
                     int32_t mute_mask,
                     int32_t loop_count,
                     int32_t untimed_secs);

/* Stop current playback cleanly and join playback thread. */
void    kog_dec_stop(void);

/* Live controls (instant, thread-safe). */
int32_t kog_dec_set_pause(int32_t paused);
int32_t kog_dec_seek_ms(int64_t pos_ms);
void    kog_dec_set_volume(int32_t vol_pct, int32_t muted);
void    kog_dec_set_mute_mask(int32_t mute_mask);

/* Live playback status polling (atomic, lock-free). */
int32_t     kog_dec_is_playing(void);
int32_t     kog_dec_is_paused(void);
int64_t     kog_dec_position_ms(void);
int64_t     kog_dec_duration_ms(void);
int32_t     kog_dec_is_eof(void);
int32_t     kog_dec_has_error(void);
const char *kog_dec_last_error(void);
const char *kog_dec_active_decoder(void);

/* Real-time PCM spectrum (6-band Dynamic Island WaveformMeter + 40-band Visualizer) & 256-sample oscilloscope. */
int32_t     kog_dec_get_levels_6(double *out_6);
const char *kog_dec_get_visualizer_json(void);

/* Live Channel Inspector (Keyboards, Tracker, Piano Roll, and MML Score). */
void        kog_dec_set_inspection_enabled(int32_t enabled);
const char *kog_dec_channel_snapshot_json(int32_t include_tracker);
const char *kog_dec_piano_roll_json(void);
const char *kog_dec_mml_state_json(int32_t bars_per_line);
const char *kog_dec_mml_bar_html(int32_t index, int32_t bars_per_line);
const char *kog_dec_mml_export_text(void);

/* Exact Rust-parity waveform & visualizer analysis helpers (also used by automated tests). */
size_t      kog_dec_waveform_frame_len(uint32_t sample_rate);
void        kog_dec_waveform_levels(const float *mono, size_t len, uint32_t sample_rate, double *out_6);
void        kog_dec_visualizer_spectrum(const float *mono_2048, uint32_t sample_rate, float *out_40);

/* Synchronous fast metadata & decoded PCM RMS probe (stores result in internal probe buffer).
 * Returns 1 on success, 0 on failure. */
int32_t     kog_dec_probe_file(const char *path, int32_t loop_count, int32_t untimed_secs);
const char *kog_dec_probe_decoder(void);
const char *kog_dec_probe_title(void);
const char *kog_dec_probe_artist(void);
const char *kog_dec_probe_album(void);
const char *kog_dec_probe_system(void);
int64_t     kog_dec_probe_duration_sec(void);
const char *kog_dec_probe_rms_label(void);
double      kog_dec_probe_rms_db(void);
int32_t     kog_dec_probe_voice_count(void);
const char *kog_dec_probe_voice_name(int32_t index);
const char *kog_dec_probe_error(void);

/* Direct PCM decode test helper: decodes up to max_frames stereo float frames and computes RMS dBFS.
 * Useful for automated verification without touching audio output. */
int32_t kog_dec_decode_rms(const char *path,
                           int32_t max_frames,
                           double *out_rms_db,
                           int64_t *out_frames_decoded,
                           char *out_decoder,
                           size_t out_decoder_cap,
                           char *out_error,
                           size_t out_error_cap);

#ifdef __cplusplus
}
#endif

#endif /* KOG_DECODERS_H */
