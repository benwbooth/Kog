//! The desktop's visualizer and inspector analysis for the iOS frontend:
//! the spectrum and scope frame, the playing row's level meter and the
//! piano roll, all from the same code Qt and the web use.
use std::ffi::{CStr, CString, c_char};
use std::ptr;
use std::slice;

use kog_audio::playback_order::waveform;
use kog_inspection::piano_roll::PianoRoll;

/// The visualizer frame for `count` samples (newest last) at `rate`:
/// 256 scope samples into `wave`, 40 spectrum bands (0…1) into `bands`.
///
/// # Safety
/// `samples` holds `count` floats; `wave` 256 and `bands` 40.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn kog_visualizer_frame(samples: *const f32, count: usize, rate: u32, wave: *mut f32, bands: *mut f32) {
    if samples.is_null() || wave.is_null() || bands.is_null() {
        return;
    }
    let input = unsafe { slice::from_raw_parts(samples, count) };
    let (scope, spectrum) = kog_audio::visualizer::analyze(input, rate);
    unsafe {
        ptr::copy_nonoverlapping(scope.as_ptr(), wave, scope.len().min(256));
        ptr::copy_nonoverlapping(spectrum.as_ptr(), bands, spectrum.len().min(40));
    }
}

/// The playing row's six-bar level meter (as the Dynamic Island measures
/// it), 0…1 into `levels`. Returns the bar count.
///
/// # Safety
/// `samples` holds `count` floats and `levels` room for 6.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn kog_meter_levels(samples: *const f32, count: usize, rate: u32, levels: *mut f32) -> usize {
    if samples.is_null() || levels.is_null() {
        return 0;
    }
    let input = unsafe { slice::from_raw_parts(samples, count) };
    let bars = waveform::levels(input, rate);
    for (index, level) in bars.iter().enumerate() {
        unsafe { *levels.add(index) = waveform::displayed(*level) };
    }
    bars.len()
}

/// A piano roll. Free with `kog_piano_roll_free`.
#[unsafe(no_mangle)]
pub extern "C" fn kog_piano_roll_new() -> *mut PianoRoll {
    Box::into_raw(Box::default())
}

/// # Safety
/// `roll` came from `kog_piano_roll_new` and is freed once.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn kog_piano_roll_free(roll: *mut PianoRoll) {
    if !roll.is_null() {
        drop(unsafe { Box::from_raw(roll) });
    }
}

/// Add a channel snapshot (the inspector's JSON; empty or invalid clears
/// the roll) and return the roll as JSON: position, lanes and the bars of
/// the last ten seconds. Free the reply with `kog_audio_string_free`.
///
/// # Safety
/// `roll` came from `kog_piano_roll_new`; `snapshot` is a C string.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn kog_piano_roll_update(roll: *mut PianoRoll, snapshot: *const c_char) -> *mut c_char {
    let Some(roll) = (unsafe { roll.as_mut() }) else { return ptr::null_mut() };
    // Only what the roll reads (the phone's snapshots leave out the rest).
    #[derive(serde::Deserialize)]
    struct Notes {
        #[serde(default)]
        position: f64,
        #[serde(default)]
        playing: bool,
        #[serde(default)]
        seeking: bool,
        #[serde(default)]
        channels: Vec<kog_inspection::Channel>,
    }
    let parsed = (!snapshot.is_null())
        .then(|| unsafe { CStr::from_ptr(snapshot) }.to_str().ok())
        .flatten()
        .and_then(|text| serde_json::from_str::<Notes>(text).ok());
    match parsed {
        Some(snapshot) if snapshot.playing || snapshot.seeking => {
            if !snapshot.seeking {
                roll.update(snapshot.position, &snapshot.channels);
            }
        }
        _ => roll.clear(),
    }
    let since = roll.position - 10.0;
    let view = serde_json::json!({
        "position": roll.position,
        "lanes": roll.lanes,
        "bars": roll.bars.iter().filter(|bar| bar.end >= since).collect::<Vec<_>>(),
    });
    CString::new(view.to_string()).map(CString::into_raw).unwrap_or(ptr::null_mut())
}
