//! The application session. Frontends own ports and views, never queue mutations
//! or asynchronous command ordering. Multiple instances are independent.
use crate::{
    NavigationEvent, OrderTrack, PlaybackDecision, PlaybackOrder, RepeatMode, ShuffleMode,
};
use crate::{radio::RadioBuffer, selection::Selection, sort::SortRow, workspace};
use serde::{Deserialize, Serialize};
use serde_json::Value;
use std::collections::{BTreeMap, VecDeque};

/// A platform may attach resolved decoder data to an entry. Only its durable
/// locator and metadata cross the persistence boundary.
pub trait Item: Clone {
    fn entry(&self) -> Value;
    fn metadata(&self) -> SortRow;
}

impl Item for Value {
    fn entry(&self) -> Value {
        self.clone()
    }
    fn metadata(&self) -> SortRow {
        metadata_from_json(self)
    }
}

fn same_locator(a: &Value, b: &Value) -> bool {
    ["kind", "path", "entry", "fragment"]
        .into_iter()
        .all(|key| {
            let default = if key == "kind" { "local" } else { "" };
            a[key].as_str().unwrap_or(default) == b[key].as_str().unwrap_or(default)
        })
}

/// Whether a queue entry is `source` itself or one of the songs a playlist row
/// expanded into: a row without a fragment plays as `#0`, `#1`... (multi-song
/// files, and single files that report one subsong).
fn expands_from(source: &Value, expanded: &Value) -> bool {
    let fragment = source["fragment"].as_str().unwrap_or("");
    ["kind", "path", "entry"].into_iter().all(|key| {
        let default = if key == "kind" { "local" } else { "" };
        source[key].as_str().unwrap_or(default) == expanded[key].as_str().unwrap_or(default)
    }) && (fragment.is_empty() || fragment == expanded["fragment"].as_str().unwrap_or(""))
}

/// Common projection for the HTTP, Swift and Kotlin track representations.
pub fn metadata_from_json(value: &Value) -> SortRow {
    let text = |key: &str| {
        value
            .get(key)
            .and_then(Value::as_str)
            .or_else(|| {
                value
                    .get("metadata")
                    .and_then(|m| m.get(key))
                    .and_then(Value::as_str)
            })
            .unwrap_or_default()
            .to_owned()
    };
    let number = |key: &str| {
        value
            .get(key)
            .and_then(Value::as_f64)
            .or_else(|| {
                value
                    .get("metadata")
                    .and_then(|m| m.get(key))
                    .and_then(Value::as_f64)
            })
            .or_else(|| {
                text(key)
                    .split('/')
                    .next()
                    .and_then(|s| s.parse::<f64>().ok())
            })
    };
    let path = text("path");
    let entry = text("entry");
    let filename = if entry.is_empty() { &path } else { &entry }
        .rsplit(['/', '\\'])
        .next()
        .unwrap_or_default()
        .to_owned();
    let title = [text("title"), text("name"), filename.clone()]
        .into_iter()
        .find(|s| !s.is_empty())
        .unwrap_or_default();
    SortRow {
        original: number("queueOrder"),
        title,
        artist: text("artist"),
        album: text("album"),
        album_artist: text("albumArtist"),
        composer: text("composer"),
        genre: text("genre"),
        year: number("year"),
        disc_number: number("discNumber").or_else(|| number("disc_number")),
        track_number: number("trackNumber").or_else(|| number("track_number")),
        duration: number("duration").filter(|v| *v > 0.0).map(|v| v / 1000.0),
        file_size_bytes: number("fileSizeBytes"),
        sample_rate: number("sampleRate"),
        bits_per_sample: number("bitsPerSample"),
        bitrate: number("bitrate"),
        channels: number("channels"),
        codec: text("codec"),
        path: if entry.is_empty() {
            path
        } else {
            format!("{path}/{entry}")
        },
        filename,
        star: value["star"].as_bool().unwrap_or(false),
    }
}

#[derive(Clone, Debug, PartialEq, Eq, Serialize, Deserialize)]
pub struct Token {
    pub session: String,
    pub incarnation: u64,
    pub serial: u64,
}

#[derive(Clone, Copy, Debug, Default, PartialEq, Eq, Serialize, Deserialize)]
#[serde(rename_all = "snake_case")]
pub enum Transport {
    #[default]
    Stopped,
    Starting,
    Playing,
    Paused,
}

#[derive(Clone, Debug, Serialize, Deserialize)]
#[serde(tag = "op", rename_all = "snake_case")]
pub enum Command<T> {
    Append {
        tracks: Vec<T>,
        #[serde(default)]
        action: workspace::QueueAction,
    },
    Replace {
        tracks: Vec<T>,
        current: Option<usize>,
    },
    Insert {
        index: usize,
        tracks: Vec<T>,
    },
    ReplaceRange {
        start: usize,
        end: usize,
        tracks: Vec<T>,
    },
    ReloadOutput,
    /// Pick up where the last run stopped: play (or hold paused) the row
    /// with this id from `seconds` in. Ignored when the row is gone.
    ResumeAt {
        row: u64,
        seconds: f64,
        playing: bool,
    },
    Remove {
        indices: Vec<usize>,
    },
    Move {
        indices: Vec<usize>,
        target: usize,
    },
    Reorder {
        indices: Vec<usize>,
    },
    Clear,
    UpdateItem {
        index: usize,
        track: T,
    },
    Metadata {
        rows: Vec<SortRow>,
    },
    Select {
        command: crate::selection::Command,
    },
    Filter {
        query: String,
    },
    Sort {
        column: String,
        descending: bool,
        #[serde(default)]
        physical: bool,
    },
    Workspace {
        command: workspace::Command,
    },
    WorkspaceRestore {
        value: Value,
    },
    AppendQueueToWorkspace {
        #[serde(default)]
        selected_only: bool,
    },
    AppendToTab {
        key: String,
        scope: String,
        entries: Vec<Value>,
    },
    Expand {
        scope: String,
        entries: Vec<Value>,
        #[serde(default)]
        action: workspace::QueueAction,
    },
    Collect {
        scope: String,
        path: String,
        query: String,
        root: String,
        #[serde(default)]
        action: workspace::QueueAction,
    },
    Complete {
        token: Token,
        result: IoResult<T>,
    },
    Play {
        index: usize,
    },
    Activate {
        index: usize,
    },
    Toggle,
    Pause,
    Resume,
    Stop,
    Seek {
        seconds: f64,
    },
    Volume {
        value: f64,
    },
    Navigate {
        event: NavigationEvent,
    },
    Output {
        token: Token,
        event: OutputEvent,
    },
    Shuffle {
        mode: ShuffleMode,
    },
    Repeat {
        mode: RepeatMode,
    },
    CycleShuffle,
    CycleRepeat,
    ToggleQueued {
        indices: Vec<usize>,
    },
    ToggleStopAfter {
        indices: Vec<usize>,
    },
    ClearQueued,
    Radio {
        enabled: bool,
        scope: String,
        root: String,
        #[serde(default)]
        reshuffle: bool,
    },
    RefillRadio,
    Scopes {
        scopes: Vec<String>,
    },
}

#[derive(Clone, Debug, Serialize, Deserialize)]
#[serde(tag = "kind", rename_all = "snake_case")]
pub enum IoResult<T> {
    Loaded { entries: Vec<Value> },
    Saved,
    Expanded { tracks: Vec<T> },
    Radio { tracks: Vec<T>, exhausted: bool },
    Failed { error: String },
}

#[derive(Clone, Debug, Serialize, Deserialize)]
#[serde(tag = "event", rename_all = "snake_case")]
pub enum OutputEvent {
    Started,
    Failed { error: String },
    Ended,
    Progress { seconds: f64, duration: f64 },
}

#[derive(Clone, Debug, Serialize, Deserialize)]
#[serde(tag = "action", rename_all = "snake_case")]
pub enum Effect {
    Load {
        token: Token,
        scope: String,
        playlist_id: i64,
    },
    Save {
        token: Token,
        scope: String,
        playlist_id: i64,
        entries: Vec<Value>,
        expected_entries: Vec<Value>,
    },
    Expand {
        token: Token,
        scope: String,
        entries: Vec<Value>,
    },
    Collect {
        token: Token,
        scope: String,
        path: String,
        query: String,
        root: String,
    },
    Radio {
        token: Token,
        scope: String,
        root: String,
        enabled: bool,
        reshuffle: bool,
        reset: bool,
    },
    Play {
        token: Token,
        index: usize,
        seconds: f64,
        playing: bool,
    },
    Pause,
    Resume,
    Stop,
    Seek {
        seconds: f64,
    },
    Volume {
        value: f64,
    },
    QueueChanged {
        old_to_new: Vec<Option<usize>>,
    },
    Persist {
        value: Value,
    },
}

#[derive(Clone, Debug, Serialize, Deserialize)]
enum Pending<T> {
    Load {
        key: String,
        generation: u64,
        scope: String,
    },
    Save {
        key: String,
        revision: u64,
        scope: String,
    },
    Expand {
        action: workspace::QueueAction,
        transport_epoch: u64,
        scope: String,
        ready: Option<Result<Vec<T>, String>>,
    },
    Playlist {
        scope: String,
        request: u64,
        prefix: bool,
        /// The clicked entry alone (neither the songs before nor after it).
        #[serde(default)]
        head: bool,
        /// Which part of the songs after the clicked one.
        #[serde(default)]
        part: usize,
    },
    Radio {
        generation: u64,
        scope: String,
    },
}

impl<T> Pending<T> {
    fn scope(&self) -> &str {
        match self {
            Self::Load { scope, .. }
            | Self::Save { scope, .. }
            | Self::Expand { scope, .. }
            | Self::Playlist { scope, .. }
            | Self::Radio { scope, .. } => scope,
        }
    }
}

#[derive(Clone, Debug, Serialize, Deserialize)]
struct OutputRequest {
    token: Token,
    row: u64,
    previous: Option<u64>,
    automatic: bool,
    #[serde(default)]
    started: bool,
}

/// An explicit append is one undo step, including while its I/O is pending.
/// Row identities let undo leave unrelated rows and the current output alone.
#[derive(Clone, Debug, Serialize, Deserialize)]
struct QueueAppend {
    scope: String,
    entries: Vec<Value>,
    token: u64,
    /// Later parts of a large append, read separately so the first songs
    /// arrive at once instead of after every file has been read.
    #[serde(default)]
    more: Vec<u64>,
    rows: Vec<u64>,
}

impl QueueAppend {
    fn tokens(&self) -> impl Iterator<Item = u64> + '_ {
        std::iter::once(self.token).chain(self.more.iter().copied())
    }
}

/// Songs read per part of a large append.
const APPEND_PART: usize = 24;
/// Songs after a clicked playlist song read first, then per later part.
const PLAYLIST_NEXT: usize = 8;
const PLAYLIST_PART: usize = 48;

/// The suffix parts that have arrived in order from `from`, joined, and
/// how many parts that covers.
fn ready_parts<T: Clone>(load: &PlaylistRequest<T>, from: usize) -> (Vec<T>, usize) {
    let mut tracks = vec![];
    let mut next = from;
    while let Some(Some(part)) = load.after_parts.get(next) {
        tracks.extend(part.iter().cloned());
        next += 1;
    }
    (tracks, next)
}

/// A reorder or removal as one undo step: the row order before it, the rows
/// it dropped, and the next row id then, so rows appended since survive.
#[derive(Clone, Debug, Serialize, Deserialize)]
struct QueueRows<T> {
    order: Vec<u64>,
    dropped: Vec<(u64, T)>,
    next_row: u64,
}

#[derive(Clone, Debug, Serialize, Deserialize)]
#[serde(untagged)]
enum QueueEdit<T> {
    Append(QueueAppend),
    Rows(QueueRows<T>),
}

impl<T> QueueEdit<T> {
    fn owns(&self, serial: u64) -> bool {
        match self {
            QueueEdit::Append(edit) => edit.tokens().any(|token| token == serial),
            QueueEdit::Rows(_) => false,
        }
    }
}

/// Stable identities connect draft rows to the queue that plays them, including
/// separate occurrences of the same song.
#[derive(Clone, Debug, Serialize, Deserialize)]
struct PlaylistPlayback {
    key: String,
    source_rows: Vec<u64>,
    queue_rows: Vec<u64>,
    targets: Vec<Option<u64>>,
}

/// Expand the prefix separately so an archive or multi-song file before the
/// clicked row cannot shift the requested starting song. Both halves commit
/// together, and a newer transport command invalidates the pending start.
#[derive(Clone, Debug, Serialize, Deserialize)]
struct PlaylistRequest<T> {
    request: u64,
    transport_epoch: u64,
    before: Option<Vec<T>>,
    after: Option<Vec<T>>,
    #[serde(default)]
    source: Option<(String, Vec<(u64, Value)>, usize)>,
    /// The clicked entry alone, expanded first so it starts at once.
    #[serde(default)]
    head: Option<Vec<T>>,
    /// The songs after the clicked one, read in parts (the next few first)
    /// so playback can move on long before a big playlist is fully read.
    #[serde(default)]
    after_parts: Vec<Option<Vec<T>>>,
    /// Once the clicked song plays: where its block starts in the queue, how
    /// many songs came before it and from it, and which halves are in.
    #[serde(default)]
    committed: Option<Committed>,
}

#[derive(Clone, Debug, Default, Serialize, Deserialize)]
struct Committed {
    start: usize,
    before_len: usize,
    head_len: usize,
    before_in: bool,
    after_in: bool,
    /// Songs after the clicked one already in the queue, and from how many parts.
    #[serde(default)]
    after_len: usize,
    #[serde(default)]
    parts_in: usize,
}

#[derive(Clone, Debug, Serialize, Deserialize)]
pub struct Session<T> {
    id: String,
    incarnation: u64,
    serial: u64,
    revision: u64,
    next_row: u64,
    rows: Vec<u64>,
    queue: Vec<T>,
    metadata: Vec<SortRow>,
    current: Option<usize>,
    transport: Transport,
    position: f64,
    duration: f64,
    volume: f64,
    selection: Selection,
    order: PlaybackOrder,
    workspace: workspace::Workspace,
    filter: String,
    sort_column: String,
    descending: bool,
    physical_sort: bool,
    visible: Vec<usize>,
    pending: BTreeMap<u64, Pending<T>>,
    expansion_order: VecDeque<u64>,
    #[serde(default)]
    playlist_request: Option<PlaylistRequest<T>>,
    #[serde(default)]
    playlist_playback: Option<PlaylistPlayback>,
    /// Rows of the playlist being played from its tab. They live in `queue`
    /// so playback and navigation work as for any song, but the play queue
    /// never shows them: playing a playlist leaves the queue as it was.
    #[serde(default)]
    playlist_rows: Vec<u64>,
    /// A playlist song ended before the songs after it were read: play the
    /// next one as soon as it arrives.
    #[serde(default)]
    awaiting_playlist: bool,
    #[serde(default)]
    append_undo: Vec<QueueEdit<T>>,
    #[serde(default)]
    append_redo: Vec<QueueEdit<T>>,
    output: Option<OutputRequest>,
    transport_epoch: u64,
    radio: RadioBuffer<T>,
    radio_scope: String,
    radio_root: String,
    scopes: Vec<String>,
    error: Option<String>,
    /// How much of the song now playing has been heard. Not persisted: a
    /// restart starts counting again.
    #[serde(skip)]
    listen: Option<ListenState>,
    /// Songs whose playback ended, for the listening history.
    #[serde(skip)]
    listens: Vec<Listen>,
}

#[derive(Clone, Debug, Default)]
struct ListenState {
    row: u64,
    entry: Value,
    metadata: SortRow,
    listened: f64,
    last: Option<f64>,
    duration: f64,
    finished: bool,
}

/// One song's playback, from start until it ended, was skipped or stopped:
/// what the listening history records. `listened` counts the seconds heard,
/// so seeking ahead does not count as listening.
#[derive(Clone, Debug, Serialize)]
pub struct Listen {
    pub entry: Value,
    pub metadata: SortRow,
    pub listened: f64,
    pub duration: f64,
    /// The song played to its end.
    pub finished: bool,
}

/// Progress updates further apart than this are a seek, not listening.
const LISTEN_STEP_LIMIT: f64 = 3.0;

#[derive(Debug, Serialize)]
pub struct Snapshot<'a, T> {
    pub session_id: &'a str,
    pub revision: u64,
    pub queue: &'a [T],
    pub row_ids: &'a [u64],
    pub current: Option<usize>,
    pub transport: Transport,
    pub position: f64,
    pub duration: f64,
    pub volume: f64,
    pub selection: &'a Selection,
    pub shuffle: ShuffleMode,
    pub repeat: RepeatMode,
    pub queued: &'a [usize],
    pub stop_after: Vec<usize>,
    pub workspace: workspace::Snapshot,
    pub filter: &'a str,
    pub sort_column: &'a str,
    pub descending: bool,
    pub visible: &'a [usize],
    pub output_token: Option<&'a Token>,
    pub radio_enabled: bool,
    pub radio_waiting: bool,
    pub radio_pending: bool,
    pub radio_ready: usize,
    pub error: Option<&'a str>,
}

impl<T: Item> Session<T> {
    pub fn new(
        id: impl Into<String>,
        incarnation: u64,
        shuffle: ShuffleMode,
        repeat: RepeatMode,
    ) -> Self {
        Self {
            id: id.into(),
            incarnation,
            serial: 0,
            revision: 0,
            next_row: 1,
            rows: vec![],
            queue: vec![],
            metadata: vec![],
            current: None,
            transport: Transport::Stopped,
            position: 0.0,
            duration: 0.0,
            volume: 1.0,
            selection: Selection::default(),
            order: PlaybackOrder::new(shuffle, repeat, incarnation),
            workspace: workspace::Workspace::default(),
            filter: String::new(),
            sort_column: "index".into(),
            descending: false,
            physical_sort: true,
            visible: vec![],
            pending: BTreeMap::new(),
            expansion_order: VecDeque::new(),
            playlist_request: None,
            playlist_playback: None,
            playlist_rows: vec![],
            awaiting_playlist: false,
            append_undo: vec![],
            append_redo: vec![],
            output: None,
            transport_epoch: 0,
            radio: RadioBuffer::default(),
            radio_scope: String::new(),
            radio_root: String::new(),
            scopes: vec![],
            error: None,
            listen: None,
            listens: vec![],
        }
    }
    /// Songs that stopped playing since the last call, oldest first, for the
    /// host to record in the listening history.
    pub fn take_listens(&mut self) -> Vec<Listen> {
        std::mem::take(&mut self.listens)
    }
    /// Show the pinned Home tab. Hosts with a Home view call this after
    /// creating or restoring the session.
    pub fn enable_home(&mut self) {
        self.workspace.enable_home();
    }
    fn begin_listen(&mut self, index: usize) {
        self.finish_listen();
        let Some(row) = self.rows.get(index).copied() else { return };
        self.listen = Some(ListenState {
            row,
            entry: self.queue[index].entry(),
            metadata: self.metadata.get(index).cloned().unwrap_or_default(),
            ..ListenState::default()
        });
    }
    fn finish_listen(&mut self) {
        if let Some(listen) = self.listen.take() {
            if listen.listened > 0.0 || listen.finished {
                self.listens.push(Listen {
                    entry: listen.entry,
                    metadata: listen.metadata,
                    listened: listen.listened,
                    duration: listen.duration,
                    finished: listen.finished,
                });
            }
        }
    }
    pub fn id(&self) -> &str {
        &self.id
    }
    pub fn queue(&self) -> &[T] {
        &self.queue
    }
    pub fn current(&self) -> Option<usize> {
        self.current
    }
    /// Where the song a `Play` effect asked for is in the queue now. A host
    /// that handles effects after later commands have run must use this, not
    /// the effect's index: songs loaded in before the clicked one (the rest
    /// of a playlist) shift it.
    pub fn output_index(&self, token: &Token) -> Option<usize> {
        let output = self.output.as_ref().filter(|output| &output.token == token)?;
        self.rows.iter().position(|row| *row == output.row)
    }
    pub fn order(&self) -> &PlaybackOrder {
        &self.order
    }
    /// The song that should play after the current one ends, without
    /// advancing anything: clients fetch it ahead so it starts at once.
    pub fn upcoming(&self) -> Option<usize> {
        let current = self.current?;
        if self.order.should_stop_after(current) {
            return None;
        }
        self.order
            .clone()
            .next(&self.order_tracks(), Some(current), true)
            .filter(|index| *index != current)
    }
    pub fn selection(&self) -> &Selection {
        &self.selection
    }
    pub fn visible(&self) -> &[usize] {
        &self.visible
    }
    /// Songs in the tab in front: the play queue as shown, or a playlist tab.
    pub fn shown_count(&self) -> usize {
        match self.workspace.active_rows() {
            Some((_, rows)) => rows.len(),
            None => self.visible.len(),
        }
    }
    pub fn workspace_model(&self) -> &workspace::Workspace {
        &self.workspace
    }
    pub fn workspace(&self) -> workspace::Snapshot {
        self.workspace_for_selection(self.selection.indices.len())
    }
    pub fn workspace_for_selection(&self, selected: usize) -> workspace::Snapshot {
        let mut view = self.workspace.snapshot_for(self.queue.len(), selected);
        view.current = self.workspace_current_index();
        if view.active == workspace::QUEUE_TAB && view.pending_close.is_none() {
            view.actions.append = true;
            view.can_undo = !self.append_undo.is_empty();
            view.can_redo = !self.append_redo.is_empty();
            view.actions.undo = view.can_undo;
            view.actions.redo = view.can_redo;
            view.selected = self.selection.indices.clone();
            view.actions.select_all = !self.visible.is_empty();
            view.actions.clear_selection = !self.selection.indices.is_empty();
            view.actions.remove = !self.selection.indices.is_empty();
            view.actions.clear = !self.queue.is_empty();
            view.actions.move_up = self
                .selection
                .indices
                .iter()
                .any(|i| *i > 0 && !self.selection.indices.contains(&(i - 1)));
            view.actions.move_down =
                self.selection.indices.iter().any(|i| {
                    i + 1 < self.queue.len() && !self.selection.indices.contains(&(i + 1))
                });
        }
        view
    }
    /// Project the output's stable queue row into the active draft. Identical
    /// songs at different positions must not highlight (or activate) each other.
    pub fn workspace_current_index(&self) -> Option<usize> {
        let current = self.current?;
        let Some((key, rows)) = self.workspace.active_rows() else {
            return Some(current);
        };
        if let Some(playback) = self.playlist_playback.as_ref().filter(|p| p.key == key) {
            let queue_row = self.rows.get(current)?;
            if let Some(source) = playback
                .targets
                .iter()
                .position(|row| row.as_ref() == Some(queue_row))
            {
                return rows
                    .iter()
                    .position(|row| row.id == playback.source_rows[source]);
            }
            // A later song of a row that expanded into several follows the
            // nearest mapped row at or before it that it expanded from.
            if let Some(at) = playback.queue_rows.iter().position(|row| row == queue_row) {
                let entry = self.queue.get(current)?.entry();
                let found = playback
                    .targets
                    .iter()
                    .enumerate()
                    .filter_map(|(source, target)| {
                        let target = playback.queue_rows.iter().position(|row| Some(row) == target.as_ref())?;
                        (target <= at).then_some((target, source))
                    })
                    .max()
                    .and_then(|(_, source)| rows.iter().position(|row| row.id == playback.source_rows[source]))
                    .filter(|&index| expands_from(&rows[index].entry, &entry));
                if found.is_some() {
                    return found;
                }
            }
        }
        // Playback can also originate in the queue or another tab. A unique
        // locator is safe to project; duplicate rows require their identities.
        let entry = self.queue.get(current)?.entry();
        let unique = |matches: &dyn Fn(&Value) -> bool| {
            let mut matching = rows.iter().enumerate().filter(|(_, row)| matches(&row.entry));
            let (index, _) = matching.next()?;
            matching.next().is_none().then_some(index)
        };
        if rows.iter().any(|row| same_locator(&row.entry, &entry)) {
            unique(&|row| same_locator(row, &entry))
        } else {
            unique(&|row| expands_from(row, &entry))
        }
    }

    pub fn snapshot(&self) -> Snapshot<'_, T> {
        let mut stop_after: Vec<_> = self.order.stop_after_indices().collect();
        stop_after.sort_unstable();
        Snapshot {
            session_id: &self.id,
            revision: self.revision,
            queue: &self.queue,
            row_ids: &self.rows,
            current: self.current,
            transport: self.transport,
            position: self.position,
            duration: self.duration,
            volume: self.volume,
            selection: &self.selection,
            shuffle: self.order.shuffle_mode(),
            repeat: self.order.repeat_mode(),
            queued: self.order.queued_indices(),
            stop_after,
            workspace: self.workspace(),
            filter: &self.filter,
            sort_column: &self.sort_column,
            descending: self.descending,
            visible: &self.visible,
            output_token: self.output.as_ref().map(|o| &o.token),
            radio_enabled: self.radio.enabled(),
            radio_waiting: self.radio.waiting(),
            radio_pending: self.radio.pending(),
            radio_ready: self.radio.ready_len(),
            error: self.error.as_deref(),
        }
    }
    fn token(&mut self) -> Token {
        self.serial += 1;
        Token {
            session: self.id.clone(),
            incarnation: self.incarnation,
            serial: self.serial,
        }
    }
    fn order_tracks(&self) -> Vec<OrderTrack> {
        self.metadata
            .iter()
            .map(|m| OrderTrack {
                album: m.album.clone(),
                disc_number: m.disc_number.map(|n| n as u32),
                track_number: m.track_number.map(|n| n as u32),
            })
            .collect()
    }
    fn refresh(&mut self) {
        for (i, row) in self.metadata.iter_mut().enumerate() {
            row.original = Some(self.order.original_position(i) as f64);
        }
        let sorted = if self.physical_sort {
            (0..self.queue.len()).collect()
        } else {
            crate::sort::sorted_rows(&self.metadata, &self.sort_column, self.descending)
        };
        self.order.set_sequence(sorted.clone(), self.queue.len());
        let hidden: std::collections::HashSet<u64> = self.playlist_rows.iter().copied().collect();
        self.order.set_excluded(
            (0..self.rows.len())
                .filter(|i| hidden.contains(&self.rows[*i]))
                .collect(),
        );
        self.visible = sorted
            .into_iter()
            .filter(|i| !hidden.contains(&self.rows[*i]) && self.metadata[*i].matches(&self.filter))
            .collect();
    }
    /// The playing song is the last of a playlist's songs read so far, and
    /// more are still being read: the next one is coming, not the end.
    fn playlist_still_reading_next(&self) -> bool {
        let Some(committed) = self.playlist_request.as_ref().and_then(|load| load.committed.as_ref()) else {
            return false;
        };
        let last = committed.start + committed.before_len + committed.head_len + committed.after_len;
        !committed.after_in
            && self.current == last.checked_sub(1)
            && self.order.repeat_mode() != RepeatMode::One
            && self.order.shuffle_mode() == ShuffleMode::Off
    }
    /// Queue positions of the playing playlist's rows.
    fn playlist_indices(&self) -> Vec<usize> {
        let hidden: std::collections::HashSet<u64> = self.playlist_rows.iter().copied().collect();
        (0..self.rows.len())
            .filter(|i| hidden.contains(&self.rows[*i]))
            .collect()
    }
    fn set_playlist_rows(&mut self, start: usize, end: usize) {
        let end = end.min(self.rows.len());
        self.playlist_rows = self.rows[start.min(end)..end].to_vec();
        self.refresh();
    }
    fn changed(&mut self, old_to_new: Vec<Option<usize>>, effects: &mut Vec<Effect>) {
        self.order.remap_tracks(&old_to_new);
        self.selection.remap(&old_to_new);
        self.current = self
            .current
            .and_then(|i| old_to_new.get(i).copied().flatten());
        self.order
            .tracks_changed(&self.order_tracks(), self.current);
        self.refresh();
        effects.push(Effect::QueueChanged { old_to_new });
    }
    fn append(
        &mut self,
        tracks: Vec<T>,
        action: workspace::QueueAction,
        effects: &mut Vec<Effect>,
    ) {
        if tracks.is_empty() {
            return;
        }
        if action == workspace::QueueAction::PlayNow {
            self.order
                .set_playback_scope(None, &self.order_tracks(), self.current);
        }
        let start = self.queue.len();
        let count = tracks.len();
        for track in tracks {
            self.rows.push(self.next_row);
            self.next_row += 1;
            self.metadata.push(track.metadata());
            self.queue.push(track);
        }
        self.changed((0..start).map(Some).collect(), effects);
        if let Some(PlaybackDecision::Play(index)) =
            self.order.apply_queue_action(action, start, count)
        {
            self.play(index, false, effects);
        }
    }
    fn remove(&mut self, indices: Vec<usize>, effects: &mut Vec<Effect>) {
        let keep: Vec<_> = (0..self.queue.len())
            .filter(|i| !indices.contains(i))
            .collect();
        let mapping = (0..self.queue.len())
            .map(|i| keep.iter().position(|old| *old == i))
            .collect();
        if self.current.is_some_and(|i| indices.contains(&i)) {
            self.stop(effects)
        }
        self.queue = keep.iter().map(|i| self.queue[*i].clone()).collect();
        self.metadata = keep.iter().map(|i| self.metadata[*i].clone()).collect();
        self.rows = keep.iter().map(|i| self.rows[*i]).collect();
        self.changed(mapping, effects);
    }
    fn reorder(&mut self, order: Vec<usize>, effects: &mut Vec<Effect>) {
        if order.len() != self.queue.len() {
            self.error = Some("Invalid queue permutation".into());
            return;
        }
        let mut check = order.clone();
        check.sort_unstable();
        check.dedup();
        if check != (0..self.queue.len()).collect::<Vec<_>>() {
            self.error = Some("Invalid queue permutation".into());
            return;
        }
        let mapping = (0..order.len())
            .map(|i| order.iter().position(|old| *old == i))
            .collect();
        self.queue = order.iter().map(|i| self.queue[*i].clone()).collect();
        self.metadata = order.iter().map(|i| self.metadata[*i].clone()).collect();
        self.rows = order.iter().map(|i| self.rows[*i]).collect();
        self.changed(mapping, effects);
    }
    fn remove_recorded(&mut self, indices: Vec<usize>, effects: &mut Vec<Effect>) {
        let edit = self.rows_snapshot(&indices);
        self.remove(indices, effects);
        self.record_rows(edit);
    }
    fn reorder_recorded(&mut self, order: Vec<usize>, effects: &mut Vec<Effect>) {
        let edit = self.rows_snapshot(&[]);
        self.reorder(order, effects);
        self.record_rows(edit);
    }
    /// Clearing cancels pending appends but keeps the undo history, plus one
    /// step that brings the cleared rows back.
    fn clear_recorded(&mut self, effects: &mut Vec<Effect>) {
        let edit = self.rows_snapshot(&(0..self.queue.len()).collect::<Vec<_>>());
        let history = std::mem::take(&mut self.append_undo);
        self.clear(effects);
        self.append_undo = history;
        self.record_rows(edit);
    }
    fn stop(&mut self, effects: &mut Vec<Effect>) {
        self.finish_listen();
        self.awaiting_playlist = false;
        self.transport_epoch += 1;
        self.output = None;
        self.radio.cancel_waiting();
        self.order.cancel_navigation();
        self.transport = Transport::Stopped;
        self.position = 0.0;
        effects.push(Effect::Stop);
    }
    fn play(&mut self, index: usize, automatic: bool, effects: &mut Vec<Effect>) {
        if index >= self.queue.len() {
            return;
        }
        self.awaiting_playlist = false;
        if !automatic {
            self.order.cancel_navigation();
            self.radio.cancel_waiting();
            self.transport_epoch += 1;
        }
        self.begin_listen(index);
        let token = self.token();
        self.output = Some(OutputRequest {
            token: token.clone(),
            row: self.rows[index],
            previous: self
                .output
                .as_ref()
                .filter(|o| !o.started)
                .map(|o| o.previous)
                .unwrap_or_else(|| self.current.map(|i| self.rows[i])),
            automatic,
            started: false,
        });
        self.current = Some(index);
        self.transport = Transport::Starting;
        self.position = 0.0;
        self.duration = 0.0;
        effects.push(Effect::Play {
            token,
            index,
            seconds: 0.0,
            playing: true,
        });
    }
    fn navigate(&mut self, event: NavigationEvent, effects: &mut Vec<Effect>) {
        match self
            .order
            .navigate(&self.order_tracks(), self.current, event)
        {
            PlaybackDecision::Play(index) => self.play(index, true, effects),
            PlaybackDecision::Stop => self.stop(effects),
            PlaybackDecision::Radio => {
                if let Some(track) = self.radio.request_next() {
                    self.radio_track(track, effects)
                } else {
                    self.transport = Transport::Stopped;
                    self.output = None;
                    effects.push(Effect::Stop);
                    self.refill(false, false, effects);
                }
            }
        }
    }
    fn radio_track(&mut self, track: T, effects: &mut Vec<Effect>) {
        let index = self.queue.len();
        self.append(vec![track], workspace::QueueAction::AddToQueue, effects);
        self.order.radio_candidate(index);
        self.play(index, true, effects);
        self.refill(false, false, effects);
    }
    fn refill(&mut self, reset: bool, reshuffle: bool, effects: &mut Vec<Effect>) {
        if !reset && !self.radio.needs_refill() {
            return;
        }
        let generation = self.radio.begin_request();
        let token = self.token();
        self.pending.insert(
            token.serial,
            Pending::Radio {
                generation,
                scope: self.radio_scope.clone(),
            },
        );
        effects.push(Effect::Radio {
            token,
            scope: self.radio_scope.clone(),
            root: self.radio_root.clone(),
            enabled: self.radio.enabled(),
            reshuffle,
            reset,
        });
    }
    fn expand(
        &mut self,
        scope: String,
        entries: Vec<Value>,
        action: workspace::QueueAction,
        effects: &mut Vec<Effect>,
    ) {
        if entries.is_empty() {
            return;
        }
        let token = self.token();
        self.expansion_order.push_back(token.serial);
        self.pending.insert(
            token.serial,
            Pending::Expand {
                action,
                transport_epoch: self.transport_epoch,
                scope: scope.clone(),
                ready: None,
            },
        );
        effects.push(Effect::Expand {
            token,
            scope,
            entries,
        });
    }
    fn begin_append(&mut self, scope: String, entries: Vec<Value>, effects: &mut Vec<Effect>) {
        let mut tokens = vec![];
        for part in entries.chunks(APPEND_PART) {
            self.expand(
                scope.clone(),
                part.to_vec(),
                workspace::QueueAction::AddToQueue,
                effects,
            );
            tokens.push(self.serial);
        }
        let Some((&token, more)) = tokens.split_first() else {
            return;
        };
        self.append_undo.push(QueueEdit::Append(QueueAppend {
            scope,
            entries,
            token,
            more: more.to_vec(),
            rows: vec![],
        }));
        if self.append_undo.len() > 50 {
            self.append_undo.remove(0);
        }
    }

    fn begin_playlist(
        &mut self,
        scope: String,
        entries: Vec<Value>,
        start: usize,
        effects: &mut Vec<Effect>,
    ) {
        if start >= entries.len() {
            return;
        }
        self.transport_epoch += 1;
        self.pending
            .retain(|_, pending| !matches!(pending, Pending::Playlist { .. }));
        let request = self.token().serial;
        self.playlist_request = Some(PlaylistRequest {
            request,
            transport_epoch: self.transport_epoch,
            before: (start == 0).then(Vec::new),
            after: (start + 1 == entries.len()).then(Vec::new),
            head: None,
            after_parts: vec![],
            committed: None,
            source: self.workspace.active_rows().and_then(|(key, rows)| {
                let selected = self.workspace.snapshot().selected;
                let candidates: Vec<_> = if rows.len() == entries.len() {
                    rows.iter().collect()
                } else {
                    selected
                        .iter()
                        .filter_map(|index| rows.get(*index))
                        .collect()
                };
                (candidates.len() == entries.len()
                    && candidates
                        .iter()
                        .zip(&entries)
                        .all(|(row, entry)| &row.entry == entry))
                .then(|| {
                    (
                        key.to_owned(),
                        candidates
                            .iter()
                            .map(|row| (row.id, row.entry.clone()))
                            .collect(),
                        start,
                    )
                })
            }),
        });
        // The clicked entry is expanded on its own so it plays at once; the
        // songs before and after it join the queue around it as they load,
        // the next few first.
        let mut parts = vec![(false, true, 0, &entries[start..start + 1])];
        let after = &entries[start + 1..];
        let next = after.len().min(PLAYLIST_NEXT);
        let mut part_ranges = vec![0..next];
        let mut at = next;
        while at < after.len() {
            let end = (at + PLAYLIST_PART).min(after.len());
            part_ranges.push(at..end);
            at = end;
        }
        part_ranges.retain(|range| !range.is_empty());
        if let Some(load) = self.playlist_request.as_mut() {
            load.after_parts = vec![None; part_ranges.len()];
        }
        if let Some(range) = part_ranges.first() {
            parts.push((false, false, 0, &after[range.clone()]));
        }
        parts.push((true, false, 0, &entries[..start]));
        for (part, range) in part_ranges.iter().enumerate().skip(1) {
            parts.push((false, false, part, &after[range.clone()]));
        }
        for (prefix, head, part, entries) in parts {
            if entries.is_empty() {
                continue;
            }
            let token = self.token();
            self.pending.insert(
                token.serial,
                Pending::Playlist {
                    scope: scope.clone(),
                    request,
                    prefix,
                    head,
                    part,
                },
            );
            effects.push(Effect::Expand {
                token,
                scope: scope.clone(),
                entries: entries.to_vec(),
            });
        }
    }

    fn finish_playlist(
        &mut self,
        request: u64,
        prefix: bool,
        head: bool,
        part: usize,
        result: IoResult<T>,
        effects: &mut Vec<Effect>,
    ) {
        let Some(load) = self
            .playlist_request
            .as_mut()
            .filter(|load| load.request == request)
        else {
            return;
        };
        if load.transport_epoch != self.transport_epoch {
            self.playlist_request = None;
            return;
        }
        let tracks = match result {
            IoResult::Expanded { tracks } => tracks,
            other => {
                self.error = Some(match other {
                    IoResult::Failed { error } => error,
                    _ => "Invalid playlist expansion response".into(),
                });
                self.playlist_request = None;
                return;
            }
        };
        match (prefix, head) {
            (true, _) => load.before = Some(tracks),
            (false, true) => load.head = Some(tracks),
            (false, false) => {
                if let Some(slot) = load.after_parts.get_mut(part) {
                    *slot = Some(tracks);
                }
            }
        }
        let Some(mut committed) = load.committed.clone() else {
            // Start the clicked song as soon as it is ready, with whatever
            // else has arrived around it.
            let Some(head) = load.head.clone() else { return };
            if head.is_empty() {
                return;
            }
            let before = load.before.clone();
            let (after, parts_in) = ready_parts(load, 0);
            // The previous playlist's songs go; the play queue stays as is.
            let previous = self.playlist_indices();
            if !previous.is_empty() {
                self.remove(previous, effects);
            }
            let start = self.queue.len();
            let before_len = before.as_ref().map_or(0, Vec::len);
            let mut tracks = before.unwrap_or_default();
            tracks.extend(head.iter().cloned());
            let after_len = after.len();
            tracks.extend(after);
            let current = start + before_len;
            self.append(tracks, workspace::QueueAction::AddToQueue, effects);
            self.order.clear_queue();
            self.order.set_radio_enabled(false, &self.order_tracks(), self.current);
            self.order.set_playback_scope(
                Some((start..self.queue.len()).collect()),
                &self.order_tracks(),
                Some(current),
            );
            self.set_playlist_rows(start, self.queue.len());
            self.play(current, false, effects);
            if let Some(load) = self.playlist_request.as_mut() {
                // Playing started a new transport; the rest still belongs to it.
                load.transport_epoch = self.transport_epoch;
                let after_in = parts_in == load.after_parts.len();
                if after_in {
                    load.after = Some(vec![]);
                }
                load.committed = Some(Committed {
                    start,
                    before_len,
                    head_len: head.len(),
                    before_in: load.before.is_some(),
                    after_in,
                    after_len,
                    parts_in,
                });
            }
            self.finish_playlist_mapping();
            return;
        };
        // A half that arrived after the clicked song started: put it in place.
        if prefix && !committed.before_in {
            let tracks = load.before.clone().unwrap_or_default();
            committed.before_len = tracks.len();
            committed.before_in = true;
            let at = committed.start;
            load.committed = Some(committed.clone());
            self.replace_range(at, at, tracks, effects);
        } else if !prefix && !head && !committed.after_in {
            let (tracks, parts_in) = ready_parts(load, committed.parts_in);
            if parts_in == committed.parts_in {
                return;
            }
            let at = committed.start + committed.before_len + committed.head_len + committed.after_len;
            committed.after_len += tracks.len();
            committed.parts_in = parts_in;
            committed.after_in = parts_in == load.after_parts.len();
            if committed.after_in {
                load.after = Some(vec![]);
            }
            load.committed = Some(committed.clone());
            let arrived = !tracks.is_empty();
            self.replace_range(at, at, tracks, effects);
            if self.awaiting_playlist && arrived {
                let end = committed.start + committed.before_len + committed.head_len + committed.after_len;
                self.order.set_playback_scope(
                    Some((committed.start..end.min(self.queue.len())).collect()),
                    &self.order_tracks(),
                    self.current,
                );
                self.set_playlist_rows(committed.start, end);
                self.play(at, true, effects);
                self.finish_playlist_mapping();
                return;
            }
        } else {
            return;
        }
        let end = committed.start + committed.before_len + committed.head_len + committed.after_len;
        self.order.set_playback_scope(
            Some((committed.start..end.min(self.queue.len())).collect()),
            &self.order_tracks(),
            self.current,
        );
        self.set_playlist_rows(committed.start, end);
        self.finish_playlist_mapping();
    }

    /// Once every part of a playlist is in the queue, tie its rows to the
    /// playlist tab's rows so the tab follows playback.
    fn finish_playlist_mapping(&mut self) {
        let Some(load) = self.playlist_request.as_ref() else { return };
        let Some(committed) = load.committed.as_ref() else { return };
        if !committed.before_in || !committed.after_in {
            return;
        }
        let load = self.playlist_request.take().unwrap();
        let committed = load.committed.unwrap();
        let start = committed.start;
        let current = start + committed.before_len;
        let total = committed.before_len + committed.head_len + committed.after_len;
        let end = (start + total).min(self.queue.len());
        self.playlist_playback = load.source.map(|(key, source, clicked)| {
            let expanded: Vec<_> = self.queue[start..end].iter().map(Item::entry).collect();
            let mut targets = vec![None; source.len()];
            // Match each occurrence in order, separately on either side of the
            // clicked row so an expanded archive cannot shift its identity.
            for (source_range, queue_range) in [
                (0..clicked, 0..current - start),
                (clicked..source.len(), current - start..expanded.len()),
            ] {
                let mut next = queue_range.start;
                for index in source_range {
                    if let Some(offset) = expanded[next..queue_range.end]
                        .iter()
                        .position(|entry| expands_from(&source[index].1, entry))
                    {
                        next += offset;
                        targets[index] = Some(self.rows[start + next]);
                        next += 1;
                    }
                }
            }
            targets[clicked] = Some(self.rows[current]);
            PlaylistPlayback {
                key,
                source_rows: source.into_iter().map(|(id, _)| id).collect(),
                queue_rows: self.rows[start..end].to_vec(),
                targets,
            }
        });
    }
    fn undo_append(&mut self, redo: bool, effects: &mut Vec<Effect>) {
        if redo {
            match self.append_redo.pop() {
                Some(QueueEdit::Append(edit)) => self.begin_append(edit.scope, edit.entries, effects),
                Some(QueueEdit::Rows(edit)) => {
                    let inverse = self.restore_rows(edit, effects);
                    self.append_undo.push(QueueEdit::Rows(inverse));
                }
                None => (),
            }
            return;
        }
        let edit = match self.append_undo.pop() {
            Some(QueueEdit::Append(edit)) => edit,
            Some(QueueEdit::Rows(edit)) => {
                let inverse = self.restore_rows(edit, effects);
                self.append_redo.push(QueueEdit::Rows(inverse));
                return;
            }
            None => return,
        };
        let tokens: Vec<u64> = edit.tokens().collect();
        for token in &tokens {
            self.pending.remove(token);
        }
        self.expansion_order.retain(|serial| !tokens.contains(serial));
        let indices = self
            .rows
            .iter()
            .enumerate()
            .filter_map(|(i, id)| edit.rows.contains(id).then_some(i))
            .collect::<Vec<_>>();
        if !indices.is_empty() {
            self.remove(indices, effects);
        }
        self.append_redo.push(QueueEdit::Append(edit));
        self.finish_expansions(effects);
    }
    /// The undo step for an edit about to drop `dropping` or move rows.
    fn rows_snapshot(&self, dropping: &[usize]) -> QueueRows<T> {
        QueueRows {
            order: self.rows.clone(),
            dropped: dropping
                .iter()
                .filter_map(|&i| Some((*self.rows.get(i)?, self.queue[i].clone())))
                .collect(),
            next_row: self.next_row,
        }
    }
    /// Keep an edit's undo step unless the edit changed nothing.
    fn record_rows(&mut self, edit: QueueRows<T>) {
        if edit.order == self.rows {
            return;
        }
        self.append_redo.clear();
        self.append_undo.push(QueueEdit::Rows(edit));
        if self.append_undo.len() > 50 {
            self.append_undo.remove(0);
        }
    }
    /// Put rows back in a recorded order, returning the step that reverses
    /// this. Rows appended after the recording stay, after the restored ones.
    fn restore_rows(&mut self, edit: QueueRows<T>, effects: &mut Vec<Effect>) -> QueueRows<T> {
        use std::collections::{HashMap, HashSet};
        let position: HashMap<u64, usize> = self.rows.iter().enumerate().map(|(i, id)| (*id, i)).collect();
        let mut dropped: HashMap<u64, T> = edit.dropped.into_iter().collect();
        let recorded: HashSet<u64> = edit.order.iter().copied().collect();
        let target: Vec<u64> = edit
            .order
            .iter()
            .filter(|id| position.contains_key(id) || dropped.contains_key(id))
            .chain(self.rows.iter().filter(|id| **id >= edit.next_row && !recorded.contains(id)))
            .copied()
            .collect();
        let kept: HashMap<u64, usize> = target.iter().enumerate().map(|(i, id)| (*id, i)).collect();
        let leaving: Vec<usize> = (0..self.rows.len()).filter(|i| !kept.contains_key(&self.rows[*i])).collect();
        let inverse = self.rows_snapshot(&leaving);
        if self.current.is_some_and(|i| leaving.contains(&i)) {
            self.stop(effects)
        }
        let mapping = self.rows.iter().map(|id| kept.get(id).copied()).collect();
        let (mut queue, mut metadata) = (Vec::with_capacity(target.len()), Vec::with_capacity(target.len()));
        for id in &target {
            if let Some(&i) = position.get(id) {
                queue.push(self.queue[i].clone());
                metadata.push(self.metadata[i].clone());
            } else if let Some(track) = dropped.remove(id) {
                metadata.push(track.metadata());
                queue.push(track);
            }
        }
        self.queue = queue;
        self.metadata = metadata;
        self.rows = target;
        self.changed(mapping, effects);
        inverse
    }
    fn finish_expansions(&mut self, effects: &mut Vec<Effect>) {
        while let Some(serial) = self.expansion_order.front().copied() {
            if !matches!(
                self.pending.get(&serial),
                Some(Pending::Expand { ready: Some(_), .. })
            ) {
                break;
            }
            self.expansion_order.pop_front();
            if let Some(Pending::Expand {
                action,
                transport_epoch,
                ready: Some(result),
                ..
            }) = self.pending.remove(&serial)
            {
                match result {
                    Ok(tracks) => {
                        let action = if transport_epoch != self.transport_epoch
                            && action == workspace::QueueAction::PlayNow
                        {
                            workspace::QueueAction::AddToQueue
                        } else {
                            action
                        };
                        let epoch = self.transport_epoch;
                        let start = self.rows.len();
                        self.append(tracks, action, effects);
                        self.transport_epoch = epoch;
                        if let Some(QueueEdit::Append(edit)) = self
                            .append_undo
                            .iter_mut()
                            .find(|edit| edit.owns(serial))
                        {
                            edit.rows.extend_from_slice(&self.rows[start..]);
                        }
                        self.drop_empty_append(serial);
                    }
                    Err(error) => {
                        self.error = Some(error);
                        self.drop_empty_append(serial);
                    }
                }
            }
        }
    }
    /// An append whose parts all finished without adding a song is no undo step.
    fn drop_empty_append(&mut self, serial: u64) {
        let pending = &self.pending;
        self.append_undo.retain(|edit| match edit {
            QueueEdit::Append(append) if edit.owns(serial) => {
                !append.rows.is_empty() || append.tokens().any(|token| pending.contains_key(&token))
            }
            _ => true,
        });
    }
    fn workspace_command(&mut self, command: workspace::Command, effects: &mut Vec<Effect>) {
        if let workspace::Command::Activate { index } = &command {
            let index = *index;
            let view = self.workspace();
            if view.pending_close.is_some() {
                return;
            }
            if view.active == workspace::QUEUE_TAB {
                if index < self.queue.len() {
                    self.selection.apply(
                        crate::selection::Command::Set {
                            indices: vec![index],
                            anchor: Some(index),
                        },
                        self.queue.len(),
                        &self.visible,
                    );
                }
                self.activate(index, false, effects);
                return;
            }
            if !view.actions.queue || index >= view.entries.len() {
                return;
            }
            if view.current == Some(index) {
                // Moving a draft row does not change the song already playing.
                let _ = self.workspace.apply(workspace::Command::Select {
                    indices: vec![index],
                });
                self.activate(self.current.unwrap(), true, effects);
                return;
            }
            let target = self.playlist_playback.as_ref().and_then(|playback| {
                let (key, rows) = self.workspace.active_rows()?;
                if key != playback.key {
                    return None;
                }
                let source_id = rows.get(index)?.id;
                let source = playback
                    .source_rows
                    .iter()
                    .position(|id| *id == source_id)?;
                let id = playback.targets.get(source).copied().flatten()?;
                let target = self.rows.iter().position(|row| *row == id)?;
                if rows
                    .iter()
                    .map(|row| row.id)
                    .ne(playback.source_rows.iter().copied())
                {
                    return None;
                }
                let scope = playback
                    .queue_rows
                    .iter()
                    .map(|id| self.rows.iter().position(|row| row == id))
                    .collect::<Option<Vec<_>>>()?;
                Some((target, scope))
            });
            if let Some((target, scope)) = target {
                let _ = self.workspace.apply(workspace::Command::Select {
                    indices: vec![index],
                });
                self.order
                    .set_playback_scope(Some(scope), &self.order_tracks(), Some(target));
                self.activate(target, true, effects);
                return;
            }
        }
        if self.workspace().active == workspace::QUEUE_TAB {
            // The Edit menus use the same commands for a queue and a saved
            // draft. Keep command eligibility and selection in the session.
            if matches!(
                &command,
                workspace::Command::Selection { .. }
                    | workspace::Command::Select { .. }
                    | workspace::Command::Remove
                    | workspace::Command::Clear
                    | workspace::Command::Nudge { .. }
            ) {
                if !self.workspace().actions.allows(&command) {
                    return;
                }
                match command {
                    workspace::Command::Selection { command } => {
                        self.selection
                            .apply(command, self.queue.len(), &self.visible);
                    }
                    workspace::Command::Select { indices } => {
                        let anchor = indices.first().copied();
                        self.selection.apply(
                            crate::selection::Command::Set { indices, anchor },
                            self.queue.len(),
                            &self.visible,
                        );
                    }
                    workspace::Command::Remove => {
                        self.remove_recorded(self.selection.indices.clone(), effects)
                    }
                    workspace::Command::Clear => self.clear_recorded(effects),
                    workspace::Command::Nudge { delta } => {
                        let selected = &self.selection.indices;
                        let mut order: Vec<_> = (0..self.queue.len()).collect();
                        if delta < 0 {
                            for &index in selected {
                                if index > 0 && !selected.contains(&order[index - 1]) {
                                    order.swap(index, index - 1);
                                }
                            }
                        } else if delta > 0 {
                            for &index in selected.iter().rev() {
                                if index + 1 < order.len() && !selected.contains(&order[index + 1])
                                {
                                    order.swap(index, index + 1);
                                }
                            }
                        }
                        self.reorder_recorded(order, effects);
                    }
                    _ => unreachable!(),
                }
                return;
            }
            if matches!(command, workspace::Command::Undo | workspace::Command::Redo) {
                if self.workspace().pending_close.is_none() {
                    self.undo_append(matches!(command, workspace::Command::Redo), effects);
                }
                return;
            }
        }
        let append = match &command {
            workspace::Command::Append { entries } => Some((self.workspace().active, entries)),
            workspace::Command::AppendTo { key, entries } => Some((key.clone(), entries)),
            _ => None,
        };
        if let Some((key, entries)) = append {
            if let Some(tab) = self.workspace().tabs.iter().find(|t| t.key == key) {
                let device = tab.scope == "device";
                if entries
                    .iter()
                    .any(|e| e["kind"] != "remote" && (e["kind"] == "device") != device)
                {
                    self.error =
                        Some("Choose a playlist in the same library as these tracks.".into());
                    return;
                }
            }
        }
        match self
            .workspace
            .apply_ui(command, self.queue.len(), self.selection.indices.len())
        {
            Ok(workspace::Effect::Load {
                key,
                scope,
                playlist_id,
                generation,
            }) => {
                let token = self.token();
                self.pending.insert(
                    token.serial,
                    Pending::Load {
                        key,
                        generation,
                        scope: scope.clone(),
                    },
                );
                effects.push(Effect::Load {
                    token,
                    scope,
                    playlist_id,
                });
            }
            Ok(workspace::Effect::Save {
                key,
                scope,
                playlist_id,
                revision,
                entries,
                expected_entries,
            }) => {
                let token = self.token();
                self.pending.insert(
                    token.serial,
                    Pending::Save {
                        key,
                        revision,
                        scope: scope.clone(),
                    },
                );
                effects.push(Effect::Save {
                    token,
                    scope,
                    playlist_id,
                    entries,
                    expected_entries,
                });
            }
            Ok(workspace::Effect::Queue {
                mode,
                entries,
                scope,
                start,
            }) => {
                if mode == workspace::QueueAction::PlayNow {
                    self.begin_playlist(scope, entries, start, effects);
                } else if mode == workspace::QueueAction::AddToQueue && !entries.is_empty() {
                    self.append_redo.clear();
                    self.begin_append(scope, entries, effects);
                } else {
                    self.expand(scope, entries, mode, effects);
                }
            }
            Ok(workspace::Effect::None) => (),
            Err(error) => self.error = Some(error),
        }
    }
    fn complete(&mut self, token: Token, result: IoResult<T>, effects: &mut Vec<Effect>) {
        if token.session != self.id || token.incarnation != self.incarnation {
            return;
        }
        let Some(pending) = self.pending.remove(&token.serial) else {
            return;
        };
        let result = if !self.scopes.is_empty() && !self.scopes.iter().any(|s| s == pending.scope())
        {
            IoResult::Failed {
                error: "The operation's library is no longer connected".into(),
            }
        } else {
            result
        };
        match pending {
            Pending::Playlist {
                request, prefix, head, part, ..
            } => self.finish_playlist(request, prefix, head, part, result, effects),
            Pending::Load {
                key, generation, ..
            } => self.workspace_command(
                match result {
                    IoResult::Loaded { entries } => workspace::Command::Loaded {
                        key,
                        generation,
                        entries,
                    },
                    IoResult::Failed { error } => workspace::Command::LoadFailed {
                        key,
                        generation,
                        error,
                    },
                    _ => workspace::Command::LoadFailed {
                        key,
                        generation,
                        error: "Invalid load response".into(),
                    },
                },
                effects,
            ),
            Pending::Save { key, revision, .. } => self.workspace_command(
                match result {
                    IoResult::Saved => workspace::Command::Saved { key, revision },
                    IoResult::Failed { error } => workspace::Command::SaveFailed {
                        key,
                        revision,
                        error,
                    },
                    _ => workspace::Command::SaveFailed {
                        key,
                        revision,
                        error: "Invalid save response".into(),
                    },
                },
                effects,
            ),
            Pending::Expand {
                action,
                transport_epoch,
                scope,
                ..
            } => {
                let ready = Some(match result {
                    IoResult::Expanded { tracks } => Ok(tracks),
                    IoResult::Failed { error } => Err(error),
                    _ => Err("Invalid expansion response".into()),
                });
                self.pending.insert(
                    token.serial,
                    Pending::Expand {
                        action,
                        transport_epoch,
                        scope,
                        ready,
                    },
                );
                self.finish_expansions(effects);
            }
            Pending::Radio { generation, .. } => {
                let accepted = match result {
                    IoResult::Radio { tracks, exhausted } => {
                        self.radio.accept(generation, tracks, exhausted)
                    }
                    IoResult::Failed { error } => {
                        let accepted = self.radio.fail(generation);
                        if accepted {
                            self.error = Some(error)
                        }
                        accepted
                    }
                    _ => self.radio.fail(generation),
                };
                if accepted {
                    if let Some(track) = self.radio.take_pending() {
                        self.radio_track(track, effects)
                    } else {
                        self.refill(false, false, effects)
                    }
                }
            }
        }
    }
    pub fn dispatch(&mut self, command: Command<T>) -> Vec<Effect> {
        if let Command::Complete { token, .. } = &command {
            if token.session != self.id
                || token.incarnation != self.incarnation
                || !self.pending.contains_key(&token.serial)
            {
                return vec![];
            }
        }
        if let Command::Output { token, .. } = &command {
            if !self
                .output
                .as_ref()
                .is_some_and(|request| &request.token == token)
            {
                return vec![];
            }
        }
        // The web player dispatches Scopes ahead of every command and drops
        // its effects, so tab loads must not start from it.
        let scopes_only = matches!(&command, Command::Scopes { .. });
        let persist = !matches!(
            &command,
            Command::Output {
                event: OutputEvent::Progress { .. },
                ..
            }
        );
        let mut effects = vec![];
        self.error = None;
        match command {
            Command::Append { tracks, action } => self.append(tracks, action, &mut effects),
            Command::Replace { tracks, current } => {
                self.clear(&mut effects);
                self.append(tracks, workspace::QueueAction::AddToQueue, &mut effects);
                self.current = current.filter(|i| *i < self.queue.len());
            }
            Command::Insert { index, tracks } => {
                self.replace_range(index, index, tracks, &mut effects)
            }
            Command::ReplaceRange { start, end, tracks } => {
                self.replace_range(start, end, tracks, &mut effects)
            }
            Command::ResumeAt { row, seconds, playing } => {
                if let Some(index) = self.rows.iter().position(|id| *id == row) {
                    if self.listen.as_ref().is_none_or(|listen| listen.row != row) {
                        self.begin_listen(index);
                    }
                    if let Some(listen) = self.listen.as_mut() {
                        listen.last = Some(seconds.max(0.0));
                    }
                    self.current = Some(index);
                    self.position = seconds.max(0.0);
                    let token = self.token();
                    self.output = Some(OutputRequest {
                        token: token.clone(),
                        row,
                        previous: Some(row),
                        automatic: false,
                        started: false,
                    });
                    self.transport = if playing { Transport::Starting } else { Transport::Paused };
                    effects.push(Effect::Play { token, index, seconds: self.position, playing });
                }
            }
            Command::ReloadOutput => {
                if let Some(index) = self.current {
                    if self.transport != Transport::Stopped {
                        let playing = self.transport != Transport::Paused;
                        let token = self.token();
                        self.output = Some(OutputRequest {
                            token: token.clone(),
                            row: self.rows[index],
                            previous: Some(self.rows[index]),
                            automatic: false,
                            started: false,
                        });
                        self.transport = if playing {
                            Transport::Starting
                        } else {
                            Transport::Paused
                        };
                        effects.push(Effect::Play {
                            token,
                            index,
                            seconds: self.position,
                            playing,
                        });
                    }
                }
            }
            Command::Clear => {
                // Clearing the play queue leaves a playlist that is playing.
                let playlist = self.playlist_indices();
                if playlist.is_empty() {
                    self.clear_recorded(&mut effects)
                } else {
                    let queued = (0..self.queue.len()).filter(|i| !playlist.contains(i)).collect();
                    self.remove_recorded(queued, &mut effects)
                }
            }
            Command::Remove { indices } => {
                self.remove_recorded(indices, &mut effects);
            }
            Command::Move {
                mut indices,
                target,
            } => {
                indices.retain(|i| *i < self.queue.len());
                indices.sort_unstable();
                indices.dedup();
                let mut order: Vec<_> = (0..self.queue.len())
                    .filter(|i| !indices.contains(i))
                    .collect();
                let slot = target
                    .min(self.queue.len())
                    .saturating_sub(indices.iter().filter(|i| **i < target).count())
                    .min(order.len());
                order.splice(slot..slot, indices);
                self.reorder_recorded(order, &mut effects);
            }
            Command::Reorder { indices } => self.reorder_recorded(indices, &mut effects),
            Command::UpdateItem { index, track } => {
                if index < self.queue.len() {
                    self.metadata[index] = track.metadata();
                    self.queue[index] = track;
                    self.order
                        .album_metadata_changed(&self.order_tracks(), self.current);
                    self.refresh();
                }
            }
            Command::Metadata { rows } => {
                if rows.len() == self.queue.len() {
                    self.metadata = rows;
                    self.order
                        .album_metadata_changed(&self.order_tracks(), self.current);
                    self.refresh();
                }
            }
            Command::Select { command } => {
                let command = if matches!(command, crate::selection::Command::All) {
                    crate::selection::Command::Set {
                        indices: self.visible.clone(),
                        anchor: self.visible.first().copied(),
                    }
                } else {
                    command
                };
                self.selection
                    .apply(command, self.queue.len(), &self.visible);
            }
            Command::Filter { query } => {
                if query == self.filter {
                    return vec![];
                }
                self.filter = query;
                self.refresh()
            }
            Command::Sort {
                column,
                descending,
                physical,
            } => {
                if physical {
                    let indices = crate::sort::sorted_rows(&self.metadata, &column, descending);
                    self.reorder_recorded(indices, &mut effects);
                }
                self.sort_column = column;
                self.descending = descending;
                self.physical_sort = physical;
                self.refresh();
            }
            Command::Workspace { command } => self.workspace_command(command, &mut effects),
            Command::WorkspaceRestore { value } => match workspace::Workspace::restore(value) {
                Ok(state) => self.workspace = state,
                Err(error) => self.error = Some(error),
            },
            Command::AppendQueueToWorkspace { selected_only } => {
                let entries = self
                    .queue
                    .iter()
                    .enumerate()
                    .filter(|(i, _)| !selected_only || self.selection.indices.contains(i))
                    .map(|(_, track)| track.entry())
                    .collect();
                self.workspace_command(workspace::Command::Append { entries }, &mut effects);
            }
            Command::AppendToTab {
                key,
                scope,
                entries,
            } => {
                if key == workspace::QUEUE_TAB {
                    if self.workspace().pending_close.is_none() && !entries.is_empty() {
                        self.append_redo.clear();
                        self.begin_append(scope, entries, &mut effects);
                    }
                } else {
                    self.workspace_command(
                        workspace::Command::AppendTo { key, entries },
                        &mut effects,
                    );
                }
            }
            Command::Expand {
                scope,
                entries,
                action,
            } => self.expand(scope, entries, action, &mut effects),
            Command::Collect {
                scope,
                path,
                query,
                root,
                action,
            } => {
                let token = self.token();
                self.expansion_order.push_back(token.serial);
                self.pending.insert(
                    token.serial,
                    Pending::Expand {
                        action,
                        transport_epoch: self.transport_epoch,
                        scope: scope.clone(),
                        ready: None,
                    },
                );
                effects.push(Effect::Collect {
                    token,
                    scope,
                    path,
                    query,
                    root,
                });
            }
            Command::Complete { token, result } => self.complete(token, result, &mut effects),
            Command::Play { index } => {
                if index < self.queue.len() {
                    self.order
                        .set_playback_scope(None, &self.order_tracks(), Some(index));
                    self.play(index, false, &mut effects);
                }
            }
            Command::Activate { index } => self.activate(index, false, &mut effects),
            Command::Toggle => self.toggle(&mut effects),
            Command::Pause => {
                if self.radio.waiting() {
                    self.stop(&mut effects)
                } else if matches!(self.transport, Transport::Playing | Transport::Starting) {
                    self.transport = Transport::Paused;
                    effects.push(Effect::Pause)
                }
            }
            Command::Resume => self.resume(&mut effects),
            Command::Stop => self.stop(&mut effects),
            Command::Seek { seconds } => {
                if seconds.is_finite() {
                    self.position = seconds.max(0.0);
                    effects.push(Effect::Seek {
                        seconds: self.position,
                    })
                }
            }
            Command::Volume { value } => {
                if value.is_finite() {
                    self.volume = value.clamp(0.0, 1.0);
                    effects.push(Effect::Volume { value: self.volume })
                }
            }
            Command::Navigate { event } => {
                if matches!(event, NavigationEvent::Next | NavigationEvent::Previous) {
                    self.transport_epoch += 1;
                }
                self.navigate(event, &mut effects);
            }
            Command::Output { token, event } => {
                if let Some(request) = self.output.clone().filter(|r| r.token == token) {
                    if let Some(index) = self.rows.iter().position(|id| *id == request.row) {
                        match event {
                            OutputEvent::Started => {
                                let previous = request
                                    .previous
                                    .and_then(|row| self.rows.iter().position(|id| *id == row));
                                if !request.started {
                                    self.order.started(previous, index);
                                }
                                if let Some(output) = self.output.as_mut() {
                                    output.started = true;
                                }
                                self.current = Some(index);
                                if self.transport != Transport::Paused {
                                    self.transport = Transport::Playing;
                                }
                            }
                            OutputEvent::Failed { error } => {
                                self.error = Some(error);
                                if request.automatic {
                                    self.navigate(NavigationEvent::Failed, &mut effects)
                                } else {
                                    self.stop(&mut effects)
                                }
                            }
                            OutputEvent::Ended => {
                                if let Some(listen) = self.listen.as_mut().filter(|l| l.row == request.row) {
                                    listen.finished = true;
                                }
                                self.finish_listen();
                                if self.playlist_still_reading_next() {
                                    self.awaiting_playlist = true;
                                    self.transport = Transport::Starting;
                                } else {
                                    self.navigate(NavigationEvent::Ended, &mut effects)
                                }
                            }
                            OutputEvent::Progress { seconds, duration } => {
                                if let Some(listen) = self.listen.as_mut().filter(|l| l.row == request.row) {
                                    if seconds.is_finite() {
                                        if let Some(last) = listen.last {
                                            let step = seconds - last;
                                            if step > 0.0 && step <= LISTEN_STEP_LIMIT {
                                                listen.listened += step;
                                            }
                                        }
                                        listen.last = Some(seconds);
                                    }
                                    if duration.is_finite() && duration > 0.0 {
                                        listen.duration = duration;
                                    }
                                }
                                if seconds.is_finite() {
                                    self.position = seconds.max(0.0)
                                }
                                if duration.is_finite() {
                                    self.duration = duration.max(0.0)
                                }
                            }
                        }
                    }
                }
            }
            Command::Shuffle { mode } => {
                self.order
                    .set_shuffle_mode(mode, &self.order_tracks(), self.current)
            }
            Command::Repeat { mode } => self.order.set_repeat_mode(mode),
            Command::CycleShuffle => self.order.set_shuffle_mode(
                self.order.shuffle_mode().next(),
                &self.order_tracks(),
                self.current,
            ),
            Command::CycleRepeat => self.order.set_repeat_mode(self.order.repeat_mode().next()),
            Command::ToggleQueued { indices } => self.order.toggle_queue(&indices),
            Command::ToggleStopAfter { indices } => self.order.toggle_stop_after(&indices),
            Command::ClearQueued => self.order.clear_queue(),
            Command::Radio {
                enabled,
                scope,
                root,
                reshuffle,
            } => {
                if enabled {
                    self.order
                        .set_playback_scope(None, &self.order_tracks(), self.current);
                }
                self.order
                    .set_radio_enabled(enabled, &self.order_tracks(), self.current);
                self.radio.reset(enabled);
                self.radio_scope = scope;
                self.radio_root = root;
                self.refill(true, reshuffle, &mut effects);
            }
            Command::RefillRadio => self.refill(false, false, &mut effects),
            Command::Scopes { scopes } => self.scopes = scopes,
        }
        if self.radio.enabled() && !self.order.radio_enabled() {
            self.radio.reset(false);
            self.refill(true, false, &mut effects);
        }
        // One dispatch can drain several FIFO completions. Only the final play
        // request is still live, and views apply one mapping to the final queue.
        let live = self.output.as_ref().map(|o| &o.token);
        effects.retain(|effect| !matches!(effect,Effect::Play{token,..} if Some(token)!=live));
        let mut mapping: Option<Vec<Option<usize>>> = None;
        effects.retain(|effect| {
            if let Effect::QueueChanged { old_to_new } = effect {
                mapping = Some(match mapping.take() {
                    Some(old) => old
                        .into_iter()
                        .map(|i| i.and_then(|i| old_to_new.get(i).copied().flatten()))
                        .collect(),
                    None => old_to_new.clone(),
                });
                false
            } else {
                true
            }
        });
        if let Some(old_to_new) = mapping {
            effects.insert(0, Effect::QueueChanged { old_to_new });
        }
        // Tabs restored without their songs load them again from the library.
        for key in if scopes_only { vec![] } else { self.workspace.unloaded_tabs() } {
            if let Ok(workspace::Effect::Load {
                key,
                scope,
                playlist_id,
                generation,
            }) = self.workspace.apply(workspace::Command::Refresh { key })
            {
                let token = self.token();
                self.pending.insert(
                    token.serial,
                    Pending::Load {
                        key,
                        generation,
                        scope: scope.clone(),
                    },
                );
                effects.push(Effect::Load {
                    token,
                    scope,
                    playlist_id,
                });
            }
        }
        self.revision += 1;
        if persist {
            effects.insert(
                0,
                Effect::Persist {
                    value: self.checkpoint(),
                },
            );
        }
        effects
    }
    fn replace_range(
        &mut self,
        start: usize,
        end: usize,
        tracks: Vec<T>,
        effects: &mut Vec<Effect>,
    ) {
        let start = start.min(self.queue.len());
        let end = end.max(start).min(self.queue.len());
        let count = tracks.len();
        if self.current.is_some_and(|i| i >= start && i < end) {
            self.stop(effects)
        }
        let mapping = (0..self.queue.len())
            .map(|i| {
                if i < start {
                    Some(i)
                } else if i < end {
                    None
                } else {
                    Some(i - (end - start) + count)
                }
            })
            .collect();
        let metadata = tracks.iter().map(Item::metadata).collect::<Vec<_>>();
        let rows = (0..count)
            .map(|_| {
                let id = self.next_row;
                self.next_row += 1;
                id
            })
            .collect::<Vec<_>>();
        self.queue.splice(start..end, tracks);
        self.metadata.splice(start..end, metadata);
        self.rows.splice(start..end, rows);
        self.changed(mapping, effects);
    }
    fn clear(&mut self, effects: &mut Vec<Effect>) {
        self.stop(effects);
        let count = self.queue.len();
        self.queue.clear();
        self.rows.clear();
        self.metadata.clear();
        self.current = None;
        self.selection = Selection::default();
        self.order.clear_tracks();
        self.pending
            .retain(|_, p| !matches!(p, Pending::Expand { .. } | Pending::Playlist { .. }));
        self.playlist_request = None;
        self.playlist_playback = None;
        self.playlist_rows.clear();
        self.expansion_order.clear();
        self.append_undo.clear();
        self.append_redo.clear();
        self.changed(vec![None; count], effects);
    }
    fn activate(&mut self, index: usize, keep_scope: bool, effects: &mut Vec<Effect>) {
        match crate::selection::activate(index, self.current, self.queue.len()) {
            Some(crate::selection::Activation::Play { index }) => {
                if !keep_scope {
                    self.order
                        .set_playback_scope(None, &self.order_tracks(), Some(index));
                }
                self.play(index, false, effects);
            }
            Some(crate::selection::Activation::TogglePlayback) => self.toggle(effects),
            None => (),
        }
    }

    fn toggle(&mut self, effects: &mut Vec<Effect>) {
        if self.radio.waiting() {
            self.stop(effects)
        } else if matches!(self.transport, Transport::Playing | Transport::Starting) {
            self.transport = Transport::Paused;
            effects.push(Effect::Pause)
        } else {
            self.resume(effects)
        }
    }
    fn resume(&mut self, effects: &mut Vec<Effect>) {
        if self.transport == Transport::Paused && self.output.is_some() {
            self.transport = Transport::Playing;
            effects.push(Effect::Resume)
        } else if !self.queue.is_empty() {
            self.play(self.current.unwrap_or(0), false, effects)
        } else if self.radio.enabled() {
            self.navigate(NavigationEvent::Next, effects)
        }
    }
    /// A checkpoint contains no pending network requests or output handles.
    /// Restoring it cannot resume output or accept an old instance's callback.
    pub fn checkpoint(&self) -> Value {
        serde_json::json!({"version":1,"session_id":self.id,"queue":self.queue.iter().map(Item::entry).collect::<Vec<_>>(),
            "metadata":self.metadata,"rows":self.rows,"next_row":self.next_row,"current":self.current,
            "order":serde_json::to_string(&self.order).expect("serializable playback order"),"selection":self.selection,"workspace":self.workspace,"playlist_playback":self.playlist_playback,"playlist_rows":self.playlist_rows,"volume":self.volume,
            "filter":self.filter,"sort_column":self.sort_column,"descending":self.descending,"physical_sort":self.physical_sort,
            "radio_enabled":self.radio.enabled(),"radio_scope":self.radio_scope,"radio_root":self.radio_root})
    }
    pub fn restore(
        &mut self,
        value: Value,
        mut decode: impl FnMut(&Value) -> Result<T, String>,
    ) -> Result<(), String> {
        self.restore_with_rows(value, |entry, _| decode(entry))
    }
    /// Like `restore`, but each entry is decoded alongside the metadata row
    /// saved with it, so a frontend can rebuild its tracks from that instead
    /// of reading every file again.
    pub fn restore_with_rows(
        &mut self,
        value: Value,
        mut decode: impl FnMut(&Value, &SortRow) -> Result<T, String>,
    ) -> Result<(), String> {
        #[derive(Deserialize)]
        struct Saved {
            version: u32,
            session_id: String,
            queue: Vec<Value>,
            metadata: Vec<SortRow>,
            rows: Vec<u64>,
            next_row: u64,
            current: Option<usize>,
            order: String,
            selection: Selection,
            workspace: Value,
            #[serde(default)]
            playlist_playback: Option<PlaylistPlayback>,
            #[serde(default)]
            playlist_rows: Vec<u64>,
            volume: f64,
            filter: String,
            sort_column: String,
            descending: bool,
            physical_sort: bool,
            radio_enabled: bool,
            radio_scope: String,
            radio_root: String,
        }
        let saved: Saved = serde_json::from_value(value).map_err(|e| e.to_string())?;
        if saved.version != 1 || saved.session_id != self.id {
            return Err("Checkpoint belongs to another session or version".into());
        }
        if saved.queue.len() != saved.metadata.len() || saved.queue.len() != saved.rows.len() {
            return Err("Invalid checkpoint row data".into());
        }
        let mut next = Self::new(
            self.id.clone(),
            self.incarnation.wrapping_add(1),
            self.order.shuffle_mode(),
            self.order.repeat_mode(),
        );
        let mut mapping = vec![None; saved.queue.len()];
        for (i, entry) in saved.queue.iter().enumerate() {
            if let Ok(track) = decode(entry, &saved.metadata[i]) {
                mapping[i] = Some(next.queue.len());
                next.queue.push(track);
                next.metadata.push(saved.metadata[i].clone());
                next.rows.push(saved.rows[i]);
            }
        }
        next.next_row = saved
            .next_row
            .max(next.rows.iter().copied().max().unwrap_or(0) + 1);
        next.current = saved
            .current
            .and_then(|i| mapping.get(i).copied().flatten());
        next.order = serde_json::from_str(&saved.order).map_err(|e| e.to_string())?;
        next.order.remap_tracks(&mapping);
        next.order.cancel_navigation();
        next.selection = saved.selection;
        next.selection.remap(&mapping);
        next.workspace = workspace::Workspace::restore(saved.workspace)?;
        next.playlist_playback = saved.playlist_playback;
        next.playlist_rows = saved.playlist_rows;
        next.volume = saved.volume.clamp(0.0, 1.0);
        next.filter = saved.filter;
        next.sort_column = saved.sort_column;
        next.descending = saved.descending;
        next.physical_sort = saved.physical_sort;
        next.radio_scope = saved.radio_scope;
        next.radio_root = saved.radio_root;
        next.radio.reset(saved.radio_enabled);
        next.order
            .tracks_changed(&next.order_tracks(), next.current);
        next.refresh();
        *self = next;
        Ok(())
    }
}

/// The same backend instance is serialized between FFI calls. Its checkpoint
/// is a separate durable format: in-flight effects survive calls, not restarts.
pub fn dispatch_json(input: &str) -> Result<String, String> {
    #[derive(Deserialize)]
    struct Request {
        #[serde(default)]
        state: Option<String>,
        session_id: String,
        #[serde(default)]
        incarnation: u64,
        #[serde(default)]
        command: Option<Command<Value>>,
        #[serde(default)]
        restore: Option<Value>,
        /// Keep the session here between calls instead of round-tripping
        /// its state: the reply then has no `state`, no `checkpoint` unless
        /// asked for, and leaves out the queue, row ids and workspace while
        /// they are what the last reply sent (`queue_changed` and
        /// `workspace_changed` say when they're there). A phone playing a
        /// long queue would otherwise send it back and forth several times
        /// on every progress tick. Finished listens come back in `listens`.
        #[serde(default)]
        keep: bool,
        #[serde(default)]
        checkpoint: bool,
    }
    let request: Request = serde_json::from_str(input).map_err(|e| e.to_string())?;
    if request.keep {
        return dispatch_kept(request.session_id, request.incarnation, request.command, request.restore, request.checkpoint);
    }
    let mut session = match request.state.filter(|s| !s.is_empty()) {
        Some(state) => serde_json::from_str::<Session<Value>>(&state).map_err(|e| e.to_string())?,
        None => Session::new(
            request.session_id.clone(),
            request.incarnation,
            ShuffleMode::Off,
            RepeatMode::Off,
        ),
    };
    if session.id() != request.session_id {
        return Err("Session identity mismatch".into());
    }
    if let Some(value) = request.restore {
        session.restore(value, |v| Ok(v.clone()))?;
    }
    let effects = request
        .command
        .map(|command| session.dispatch(command))
        .unwrap_or_default();
    serde_json::to_string(
        &serde_json::json!({"state":serde_json::to_string(&session).map_err(|e|e.to_string())?,
        "snapshot":session.snapshot(),"effects":effects,"checkpoint":session.checkpoint()}),
    )
    .map_err(|e| e.to_string())
}

struct Kept {
    session: Session<Value>,
    queue_hash: Option<u64>,
    workspace_hash: Option<u64>,
}

fn kept_sessions() -> &'static std::sync::Mutex<std::collections::HashMap<(String, u64), Kept>> {
    static SESSIONS: std::sync::OnceLock<std::sync::Mutex<std::collections::HashMap<(String, u64), Kept>>> =
        std::sync::OnceLock::new();
    SESSIONS.get_or_init(Default::default)
}

/// A hash of something's JSON, written straight into the hasher (no copy
/// of a long queue as a JSON tree on every progress tick).
fn json_hash(value: &impl Serialize) -> u64 {
    use std::hash::Hasher;
    struct Writer(std::collections::hash_map::DefaultHasher);
    impl std::io::Write for Writer {
        fn write(&mut self, bytes: &[u8]) -> std::io::Result<usize> {
            self.0.write(bytes);
            Ok(bytes.len())
        }
        fn flush(&mut self) -> std::io::Result<()> {
            Ok(())
        }
    }
    let mut writer = Writer(Default::default());
    let _ = serde_json::to_writer(&mut writer, value);
    writer.0.finish()
}

fn dispatch_kept(
    id: String,
    incarnation: u64,
    command: Option<Command<Value>>,
    restore: Option<Value>,
    checkpoint: bool,
) -> Result<String, String> {
    let mut sessions = kept_sessions().lock().map_err(|_| "Session lock poisoned".to_owned())?;
    let kept = sessions.entry((id.clone(), incarnation)).or_insert_with(|| Kept {
        session: Session::new(id, incarnation, ShuffleMode::Off, RepeatMode::Off),
        queue_hash: None,
        workspace_hash: None,
    });
    if let Some(value) = restore {
        kept.session.restore(value, |v| Ok(v.clone()))?;
        kept.queue_hash = None;
        kept.workspace_hash = None;
    }
    let effects = command.map(|command| kept.session.dispatch(command)).unwrap_or_default();
    let mut view = kept.session.snapshot();
    let queue_hash = json_hash(&(view.queue, view.row_ids));
    let queue_changed = kept.queue_hash != Some(queue_hash);
    kept.queue_hash = Some(queue_hash);
    if !queue_changed {
        view.queue = &[];
        view.row_ids = &[];
    }
    let workspace_hash = json_hash(&view.workspace);
    let workspace_changed = kept.workspace_hash != Some(workspace_hash);
    kept.workspace_hash = Some(workspace_hash);
    let mut snapshot = serde_json::to_value(&view).map_err(|e| e.to_string())?;
    let object = snapshot.as_object_mut().ok_or("Invalid snapshot")?;
    if !queue_changed {
        object.remove("queue");
        object.remove("row_ids");
    }
    if !workspace_changed {
        object.remove("workspace");
    }
    let mut reply = serde_json::json!({"snapshot":snapshot,"effects":effects,
        "queue_changed":queue_changed,"workspace_changed":workspace_changed});
    if checkpoint {
        reply["checkpoint"] = kept.session.checkpoint();
    }
    // Finished listens, for the frontend to send to the listening history
    // (the Home mixes are made from it).
    let listens = kept.session.take_listens();
    if !listens.is_empty() {
        reply["listens"] = serde_json::to_value(listens).map_err(|e| e.to_string())?;
    }
    serde_json::to_string(&reply).map_err(|e| e.to_string())
}
