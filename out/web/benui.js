function sameOrigin(path) {
  const u = new URL(path, location.href);
  if (u.origin !== location.origin) throw Error("Expected a same-origin URL");
  return u;
}
if (typeof document === "undefined") {
  self.addEventListener("install", () => self.skipWaiting());
  self.addEventListener("activate", (event) =>
    event.waitUntil(self.clients.claim()),
  );

  self.addEventListener("push", (event) => {
    let data = {};
    try {
      data = event.data ? event.data.json() : {};
    } catch (_) {
      data = {
        title: self.location.hostname,
        body: event.data && event.data.text(),
      };
    }
    const actions = (data.actions || [])
      .slice(0, 2)
      .map((a, i) => ({ action: "a" + i, title: a.title }));
    event.waitUntil(
      self.registration.showNotification(data.title || self.location.hostname, {
        body: data.body || "",
        icon: "/icon.svg",
        badge: "/icon.svg",
        image: data.image || undefined,
        tag: data.tag || data.url || self.location.hostname,
        renotify: true,
        requireInteraction: actions.length > 0,
        actions,
        data,
      }),
    );
  });

  self.addEventListener("notificationclick", (event) => {
    const data = event.notification.data || {};
    event.notification.close();
    const index = event.action ? Number(event.action.slice(1)) : -1;
    const action = (data.actions || [])[index];
    if (action) {
      event.waitUntil(
        fetch(sameOrigin(action.url), { method: "POST" })
          .then(async (r) => {
            const text = r.ok
              ? await r.json().catch(() => "Done")
              : "Couldn't do that";
            return self.registration.showNotification(
              r.ok ? String(text) : "Couldn't do that",
              {
                body: r.ok ? "" : "Open the app to try again.",
                icon: "/icon.svg",
                tag: "notification-result",
              },
            );
          })
          .catch(() =>
            self.clients.openWindow(sameOrigin(data.url || "/").href),
          ),
      );
      return;
    }
    event.waitUntil(self.clients.openWindow(sameOrigin(data.url || "/").href));
  });
} else {
  (async () => {
    // Browser ABI for BenUI. Values belong to one Wasm call. Persisting a value,
    // binding an event or scheduling a completion retains the value, never its index.
    const root = document.querySelector("script[data-wasm]");
    const decoder = new TextDecoder();
    const state = Object.create(null),
      timers = new Map();
    let app,
      values = [];
    const put = (x) => (x == null ? 0 : values.push(x) - 1);
    const read = (ptr, n) =>
      decoder.decode(new Uint8Array(app.memory.buffer, ptr, Number(n)));
    function call(method, ...args) {
      const outer = values;
      values = [null];
      try {
        return app[method](...args.map(put));
      } finally {
        values = outer;
      }
    }
    function send(tag, status, result, ctx) {
      call("receive", tag, status, result, ctx);
    }
    async function request(method, url, body, tag, ctx) {
      let status = 0,
        result;
      try {
        const form = body instanceof URLSearchParams;
        const res = await fetch(sameOrigin(url), {
          method,
          body: body == null ? undefined : form ? body : JSON.stringify(body),
          headers:
            body == null || form ? {} : { "Content-Type": "application/json" },
          keepalive: method !== "GET" && document.visibilityState === "hidden",
        });
        status = res.status;
        const text = await res.text();
        if (text && !/^\s*</.test(text)) {
          try {
            result = JSON.parse(text);
          } catch {
            result = text;
          }
        }
      } catch {
        status = 0;
      }
      send(tag, status, result, ctx);
    }
    const str = (x) => String(x ?? "");
    const channels = new WeakMap();
    async function subscribe(key, worker, tag) {
      try {
        const reg = await navigator.serviceWorker.register(sameOrigin(worker));
        await navigator.serviceWorker.ready;
        if ((await Notification.requestPermission()) !== "granted")
          throw Error("Permission denied");
        const sub =
          (await reg.pushManager.getSubscription()) ||
          (await reg.pushManager.subscribe({
            userVisibleOnly: true,
            applicationServerKey: key,
          }));
        send(tag, 200, sub.toJSON(), null);
      } catch {
        send(tag, 403, "Notifications are unavailable.", null);
      }
    }
    function openMedia(video, mime, start, duration, tag, data) {
      const src = new MediaSource(),
        uri = URL.createObjectURL(src);
      const channel = { src, uri, start };
      channels.set(video, channel);
      src.onsourceopen = () => {
        src.onsourceopen = null;
        if (channels.get(video) !== channel) return;
        try {
          if (duration > 0) src.duration = duration;
          channel.buffer = src.addSourceBuffer(mime);
        } catch {
          send(tag, 415, null, data);
          return;
        }
        send(tag, 200, null, data);
      };
      video.src = uri;
    }
    function rangeEnd(video) {
      const t = video.currentTime,
        b = video.buffered;
      for (let i = 0; i < b.length; i++)
        if (b.start(i) <= t + 0.15 && b.end(i) >= t) return b.end(i);
      return t;
    }
    async function appendMedia(video, url, tag, data) {
      const ch = channels.get(video);
      if (!ch) return;
      const b = ch.buffer;
      const update = (fn) =>
        new Promise((resolve, reject) => {
          b.onupdateend = resolve;
          b.onerror = reject;
          fn();
        });
      try {
        const res = await fetch(sameOrigin(url));
        if (!res.ok) throw Error();
        const bytes = await res.arrayBuffer();
        if (channels.get(video) !== ch) return;
        if (
          video.currentTime > 45 &&
          b.buffered.length &&
          b.buffered.start(0) < video.currentTime - 40
        )
          await update(() => b.remove(0, video.currentTime - 30));
        await update(() => b.appendBuffer(bytes));
        if (ch.start > 0 && video.readyState) {
          video.currentTime = ch.start;
          ch.start = 0;
        }
      } catch {
        if (channels.get(video) === ch) send(tag, 502, null, data);
        return;
      }
      if (channels.get(video) === ch) send(tag, 200, null, data);
    }
    const env = {
      socket_open: (x) => {
        const u = sameOrigin(values[x]);
        u.protocol = u.protocol === "https:" ? "wss:" : "ws:";
        return put(new WebSocket(u));
      },
      socket_send: (x, y) => {
        const s = values[x];
        if (s?.readyState === WebSocket.OPEN) s.send(values[y]);
      },
      clipboard_read_event: (x) =>
        put(values[x].clipboardData?.getData("text/plain")),
      clipboard_write: (x) => {
        navigator.clipboard?.writeText(values[x]).catch(() => {});
      },
      local_get: (x) => {
        try {
          return put(localStorage.getItem(values[x]));
        } catch {
          return 0;
        }
      },
      local_set: (x, y) => {
        try {
          localStorage.setItem(values[x], values[y]);
        } catch {}
      },
      color_hex: (x) => put("#" + (x & 0xffffff).toString(16).padStart(6, "0")),
      document_ref: () => put(document),
      height: () => innerHeight,
      pause_media: (x) => values[x].pause(),
      fullscreen: (x) => {
        (document.fullscreenElement
          ? document.exitFullscreen()
          : values[x].requestFullscreen?.()
        )?.catch(() => {});
      },
      stringify: (x) => put(JSON.stringify(values[x], null, 2)),
      parse_json: (x) => {
        try {
          return put(JSON.parse(values[x]));
        } catch {
          return 0;
        }
      },
      slice: (x, i, j) => put(values[x]?.slice(i, j)),
      shift: (x) => put(values[x].shift()),
      blob_url: (x) => put(URL.createObjectURL(values[x])),
      revoke: (x) => URL.revokeObjectURL(values[x]),
      fetch_blob: (u, p, n, x) => {
        const tag = read(p, n),
          ctx = values[x];
        fetch(sameOrigin(values[u]))
          .then(async (r) => [r.status, r.ok ? await r.blob() : null])
          .catch(() => [0, null])
          .then(([s, b]) => send(tag, s, b, ctx));
      },
      focus: (x) => values[x].focus(),
      remove_field: (x, k) => delete values[x][values[k]],
      push_supported: () =>
        window.isSecureContext &&
        "PushManager" in window &&
        "serviceWorker" in navigator &&
        "Notification" in window,
      subscribe: (x, w, p, n) => {
        void subscribe(values[x], values[w], read(p, n));
      },
      resolve_url: (x, b) =>
        put(new URL(values[x], sameOrigin(values[b])).href),
      open_media: (x, m, t, d, p, n, y) =>
        openMedia(values[x], values[m], t, d, read(p, n), values[y]),
      append_media: (x, u, p, n, y) => {
        void appendMedia(values[x], values[u], read(p, n), values[y]);
      },
      end_media: (x) => {
        const ch = channels.get(values[x]);
        if (ch?.src.readyState === "open" && !ch.buffer.updating)
          ch.src.endOfStream();
      },
      buffered: (x) => rangeEnd(values[x]),
      lit: (p, n) => put(read(p, n)),
      eq: (x, p, n) => str(values[x]) === read(p, n),
      same: (x, y) => values[x] === values[y],
      yes: (x) => !!values[x],
      num: (x) => Number(values[x]) || 0,
      intref: (n) => put(n),
      realref: (n) => put(n),
      flag: (x) => put(!!x),
      cat: (x, y) => put(str(values[x]) + str(values[y])),
      encode: (x) => put(encodeURIComponent(str(values[x]))),
      clean: (x) => put(str(values[x]).trim()),
      lower: (x) => put(str(values[x]).toLowerCase()),
      split: (x, p, n) => put(str(values[x]).split(read(p, n))),
      join: (x, p, n) => put(values[x].join(read(p, n))),
      contains: (x, y) => str(values[x]).includes(str(values[y])),
      fixed: (x, d) => put(x.toFixed(d)),
      size_of: (x) => values[x]?.length ?? 0,
      at: (x, i) => put(values[x]?.[i]),
      obj: () => put(Object.create(null)),
      list: () => put([]),
      append: (x, y) => values[x].push(values[y]),
      g: (x, p, n) => put(values[x]?.[read(p, n)]),
      set_field: (x, p, n, y) => {
        values[x][read(p, n)] = values[y];
      },
      lookup: (x, k) => put(values[x]?.[values[k]]),
      assign: (x, k, y) => {
        values[x][values[k]] = values[y];
      },
      keys: (x) => put(Object.keys(values[x])),
      params: () => put(new URLSearchParams()),
      param: (x, p, n, v) => values[x].set(read(p, n), values[v]),
      load: (p, n) => put(state[read(p, n)]),
      save: (p, n, x) => {
        state[read(p, n)] = values[x];
      },
      el: (p, n) => put(document.getElementById(read(p, n))),
      select: (x, p, n) =>
        put((values[x] || document).querySelector(read(p, n))),
      all: (x, p, n) =>
        put((values[x] || document).querySelectorAll(read(p, n))),
      create: (x, p, n, q, m) => {
        let e = document.createElement(read(p, n));
        e.className = read(q, m);
        values[x].append(e);
        return put(e);
      },
      clone: (x, p, n) => {
        let e = document
          .querySelector("template")
          .content.querySelector(read(p, n))
          .cloneNode(true);
        values[x].append(e);
        return put(e);
      },
      glyph: (x, p, n) =>
        values[x].append(
          document
            .querySelector("template")
            .content.querySelector(".glyph-" + read(p, n))
            .cloneNode(true),
        ),
      clear: (x) => values[x].replaceChildren(),
      text: (x, y) => {
        values[x].textContent = str(values[y]);
      },
      attr: (x, p, n, y) => values[x].setAttribute(read(p, n), str(values[y])),
      toggle: (x, p, n, b) => values[x].classList.toggle(read(p, n), !!b),
      modal: (x, b) => {
        let e = values[x];
        if (b && !e.open) e.showModal();
        if (!b && e.open) e.close();
      },
      reset: (x) => values[x].reset(),
      confirm_text: (x) => confirm(str(values[x])),
      bind: (x, p, n, q, m, y) => {
        const node = values[x] || window,
          event = read(p, n),
          tag = read(q, m),
          data = values[y];
        node["on" + event] = (ev) => {
          if (event === "submit") ev.preventDefault();
          if (call("dispatch", tag, data, node, ev)) ev.preventDefault();
        };
      },
      later: (p, n, ms, q, m, x) => {
        const key = read(p, n),
          tag = read(q, m),
          ctx = values[x];
        clearTimeout(timers.get(key));
        timers.delete(key);
        if (ms >= 0)
          timers.set(
            key,
            setTimeout(() => {
              timers.delete(key);
              call("dispatch", tag, ctx, null, null);
            }, ms),
          );
      },
      hash: () => put(location.hash.slice(1)),
      navigate: (x) => {
        location.hash = values[x];
      },
      back: () => history.back(),
      width: () => innerWidth,
      day: (offset) => {
        const d = new Date();
        d.setDate(d.getDate() + offset);
        return put(d.toLocaleDateString("sv-SE"));
      },
      fetch_json: (p, n, x, y, q, m, z) => {
        void request(read(p, n), values[x], values[y], read(q, m), values[z]);
      },
      supports_mse: (p, n) => !!window.MediaSource?.isTypeSupported(read(p, n)),
      playable: (p, n) =>
        !!document.createElement("video").canPlayType(read(p, n)) ||
        !!window.MediaSource?.isTypeSupported(read(p, n)),
      play_media: (x) => {
        values[x].play().catch(() => {});
      },
      stop_media: (x) => {
        const e = values[x];
        const ch = channels.get(e);
        if (ch) {
          channels.delete(e);
          URL.revokeObjectURL(ch.uri);
        }
        e.pause();
        e.removeAttribute("src");
        e.load();
      },
    };
    try {
      const response = await fetch(sameOrigin(root.dataset.wasm));
      if (!response.ok) throw Error("Wasm request failed");
      app = (
        await WebAssembly.instantiate(await response.arrayBuffer(), { env })
      ).instance.exports;
      call("start");
    } catch (error) {
      console.error(error);
      const status = document.querySelector("[role=status]");
      if (status) {
        status.hidden = false;
        status.textContent = "Unable to start. Reload to try again.";
      }
    }
  })();
}
