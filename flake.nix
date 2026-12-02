{
  description = "Kog cross-platform music player";

  inputs = {
    # The native players (native/*) are git submodules.
    self.submodules = true;
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
    nixpkgs-intel-darwin.url = "github:NixOS/nixpkgs/nixpkgs-26.05-darwin";
    flake-utils.url = "github:numtide/flake-utils";
    crane.url = "github:ipetkov/crane";
  };

  outputs =
    inputs@{
      nixpkgs,
      nixpkgs-intel-darwin,
      flake-utils,
      crane,
      ...
    }:
    flake-utils.lib.eachDefaultSystem (
      system:
      let
        nixpkgsForSystem = if system == "x86_64-darwin" then nixpkgs-intel-darwin else nixpkgs;
        pkgs = import nixpkgsForSystem { inherit system; };
        qtModules =
          (with pkgs.qt6; [
            qtbase
            qtdeclarative
            qtsvg
            qttools
            qtwebengine
            qtwebchannel
          ])
          ++ pkgs.lib.optionals pkgs.stdenv.hostPlatform.isLinux [
            pkgs.qt6.qtwayland
            pkgs.kdePackages.layer-shell-qt
          ];
        qtEnv = pkgs.qt6.env "kog-qt-env" qtModules;
        # Keep a conservative, reproducible LGPL FFmpeg baseline. Kog's
        # GPL-3.0-or-later license also permits compatible GPLv3 FFmpeg builds.
        # Native FFmpeg audio demuxers/decoders remain available here without
        # enabling those additional components.
        kogFfmpeg = pkgs.ffmpeg-headless.override {
          withGPL = false;
          withVersion3 = false;
        };
        # Nixpkgs' libarchive omits liblz4 and otherwise launches an external
        # lz4 executable. Keep archive extraction inside the shared backend.
        kogLibarchive = pkgs.libarchive.overrideAttrs (previous: {
          buildInputs = (previous.buildInputs or [ ]) ++ [ pkgs.lz4 ];
          configureFlags = (previous.configureFlags or [ ]) ++ [ "--with-lz4" ];
        });
        # Read as a string so the store path only changes with the lock's
        # content, not with every source tree or commit.
        KOG_CARGO_VENDOR = (crane.mkLib pkgs).vendorCargoDeps {
          cargoLockContents = builtins.readFile ./Cargo.lock;
        };
        LIBCLANG_PATH = "${pkgs.llvmPackages.libclang.lib}/lib";
        # NixOS 26.11's cargo hook sets AWS_LC_SYS_USE_SYSTEM=1: provide aws-lc.
        kogLibraries = qtModules ++ [ kogFfmpeg kogLibarchive pkgs.alsa-lib pkgs.zlib pkgs.libxcb-cursor pkgs.aws-lc ];
        # What the package's setup hooks compute, propagated libraries
        # included, so the dev loop can use exactly the same search path.
        KOG_PKG_CONFIG_PATH = pkgs.runCommand "kog-pkg-config-path"
          {
            nativeBuildInputs = [ pkgs.pkg-config ];
            buildInputs = kogLibraries;
          }
          ''
            printf %s "$PKG_CONFIG_PATH" > $out
          '';
        linuxRuntimeLibraries = pkgs.lib.optionals pkgs.stdenv.hostPlatform.isLinux [
          pkgs.libxcb-cursor
        ];
      in
      {
        packages = pkgs.lib.optionalAttrs pkgs.stdenv.hostPlatform.isLinux (
          let
            craneLib = crane.mkLib pkgs;
            cargoDeps = pkgs.rustPlatform.importCargoLock { lockFile = ./Cargo.lock; allowBuiltinFetchGit = true; };
            # Build in a persistent target directory (/var/tmp/cargo-nix, exposed
            # to the sandbox by the system flake): devloop runs these same steps
            # on the working tree at every save, so the system's build of a
            # commit compiles nothing.
            persistentCargo = name: cargoArgs: ''
              runHook preBuild
              workDir=$TMPDIR/cargo-nix
              if [ -w /var/tmp/cargo-nix ]; then
                workDir=/var/tmp/cargo-nix/${name}
              fi
              # The store vendor copy only changes with Cargo.lock; the per-build
              # copy gets new mtimes, which would rebuild every dependency.
              # A fixed path for the vendored crates (a symlink, set under the lock
              # below): cargo fingerprints each dependency by its path, so a new
              # vendor folder in the store (any Cargo.lock change) rebuilt them all.
              sed -i "s|^directory = .*|directory = \"$workDir/vendor\"|" "$NIX_BUILD_TOP/.cargo/config.toml"
              (
                # Writable by everyone: each build may run as a different nixbld
                # user. Kept to this subshell so the outputs get normal modes.
                umask 000
                mkdir -p "$workDir/src" "$workDir/target"
                touch "$workDir"
                # One build at a time in this directory: devloop's builds of the
                # working tree (home-services devloop/nix-dev-build) run these
                # same steps, and two syncs into src/ would mix their files.
                exec {lock}>>"$workDir/.lock"
                flock "$lock"
                ln -sfn ${cargoDeps} "$workDir/vendor.new" && mv -fT "$workDir/vendor.new" "$workDir/vendor"
                # Nix seeds GCC with the output's hash (-frandom-seed), which
                # differs per commit and in devloop's builds; bindgen reruns on
                # any change to its clang flags, and everything above it with
                # it. A fixed seed keeps builds deterministic and reusable.
                for v in $(env | sed -n 's/^\([A-Za-z_][A-Za-z0-9_]*\)=.*-frandom-seed=.*/\1/p'); do
                  case ''${!v} in *-frandom-seed=*)
                    export "$v=$(sed 's/-frandom-seed=[^ ]*/-frandom-seed=${name}/g' <<<"''${!v}")" ;;
                  esac
                done
                # Only rewrite files whose content changed (cargo checks mtimes).
                rsync -rc --no-times --no-perms --chmod=a+rwX --delete ./ "$workDir/src/"
                # mold links several times faster than the default linker.
                export RUSTFLAGS="''${RUSTFLAGS:-} -C link-arg=-fuse-ld=mold"
                # The linker wrapper rejects output paths outside the build dir.
                export NIX_ENFORCE_PURITY=0
                cd "$workDir/src"
                # cxx-qt copies its QML exports with fs::copy, which also
                # chmods the destination: that fails on a file left by another
                # nixbld user. The exports are regenerated every build anyway.
                rm -rf "$workDir/target/cxxqt"
                # Build scripts that copy files out of the read-only store
                # (fs::copy keeps the mode): libsqlite3-sys its bindings,
                # libssh2-sys and lzfse-sys their headers. A copy left by
                # another nixbld user is read-only to this one and the script
                # panics (lzfse.h, 2026-11-25). Any build-script run whose out/
                # holds a file this user can't write goes, fingerprint
                # included: with only out/ removed cargo still thinks the
                # script ran and the crate then fails to find its outputs.
                for d in "$workDir"/target/*/build/*; do
                  [ -d "$d/out" ] || continue
                  if [ -n "$(find "$d/out" -type f ! -writable -print -quit 2>/dev/null)" ]; then
                    rm -rf "$d" "$(dirname "$(dirname "$d")")/.fingerprint/$(basename "$d")"
                    continue
                  fi
                done
                # fs::copy also chmods its destination, which only the owner
                # may: a writable file another nixbld user left in a build
                # script's out/ still fails (tree-sitter's stdlib-symbols.txt,
                # 2026-11-30). Copy such files over themselves (mode and times
                # kept) so this user owns them; cheaper than rerunning scripts.
                find "$workDir"/target -path '*/build/*/out/*' -type f ! -user "$(id -u)" -print0 2>/dev/null |
                  while IFS= read -r -d "" f; do
                    cp -p "$f" "$f.own" 2>/dev/null && mv -f "$f.own" "$f" || rm -f "$f.own"
                  done
                # A build script that copies a read-only file out of the store
                # (libsqlite3-sys's bindgen.rs) leaves a read-only copy, and its next
                # run can't copy over it: make such files writable first.
                find "$workDir"/target -path '*/build/*/out/*' -type f -user "$(id -u)" ! -perm -u+w \
                  -exec chmod a+rwX {} + 2>/dev/null || true
                # The dev profile for incremental builds, but optimized as for
                # everyday use (it's the installed app): -O3, no debug info, no
                # debug assertions or overflow checks, whatever Cargo.toml's
                # dev profile says (it's for quick test builds).
                CARGO_PROFILE_DEV_OPT_LEVEL=3 CARGO_PROFILE_DEV_DEBUG=false \
                CARGO_PROFILE_DEV_DEBUG_ASSERTIONS=false CARGO_PROFILE_DEV_OVERFLOW_CHECKS=false \
                CARGO_HOME="$NIX_BUILD_TOP/.cargo" CARGO_TARGET_DIR="$workDir/target" \
                  cargo build ${cargoArgs} --offline --locked -j "$NIX_BUILD_CORES"
                find "$workDir/target" -mindepth 1 -user "$(id -u)" ! -perm -o+w -exec chmod a+rwX {} + 2>/dev/null || true
              )
              ln -sfn "$workDir/target" target
              runHook postBuild
            '';
            # The web frontend is wasm-only and lives outside the desktop
            # workspace, so it gets its own derivation and is embedded into
            # the server at compile time.
            kogWeb = craneLib.buildPackage {
              pname = "kog-web";
              version = (builtins.fromTOML (builtins.readFile ./crates/kog-web/Cargo.toml)).package.version;
              # Preserve the repository layout: the frontend imports the
              # shared playback policy and the MML/inspection crate (whose
              # guide chapters it embeds), Qt's format icons and the
              # tracker's pixel font.
              src = pkgs.lib.fileset.toSource {
                root = ./.;
                fileset = pkgs.lib.fileset.unions [
                  ./crates/kog-web/Cargo.toml
                  ./crates/kog-web/Cargo.lock
                  ./crates/kog-web/src
                  ./crates/kog-web/index.html
                  ./crates/kog-web/style.css
                  ./crates/kog-web/manifest.webmanifest
                  ./crates/kog-web/icons
                  ./crates/kog-playback-policy
                  ./crates/kog-inspection
                  ./docs/mml-guide
                  ./qml/icons
                  ./qml/fonts
                ];
              };
              postUnpack = ''sourceRoot="$sourceRoot/crates/kog-web"'';
              cargoVendorDir = craneLib.vendorCargoDeps {
                cargoLock = ./crates/kog-web/Cargo.lock;
              };
              cargoArtifacts = null;
              doCheck = false;
              # wasm-bindgen-cli must match the lock's wasm-bindgen exactly (NixOS 26.11's default is newer).
              nativeBuildInputs = [ (let wb = (pkgs.lib.findFirst (p: p.name == "wasm-bindgen") null (builtins.fromTOML (builtins.readFile ./crates/kog-web/Cargo.lock)).package).version; in pkgs."wasm-bindgen-cli_${builtins.replaceStrings [ "." ] [ "_" ] wb}" or pkgs.wasm-bindgen-cli) pkgs.lld ];
              CARGO_TARGET_WASM32_UNKNOWN_UNKNOWN_LINKER = "wasm-ld";
              cargoBuildCommand = "cargoWithProfile build --target wasm32-unknown-unknown";
              installPhaseCommand = ''
                mkdir -p $out
                wasm-bindgen --target web --no-typescript --out-dir $out \
                  target/wasm32-unknown-unknown/release/kog_web.wasm
                cp index.html style.css manifest.webmanifest $out/
                cp -r icons $out/icons
                mkdir -p $out/fonts
                cp ../../qml/fonts/spleen-6x12.otf ../../qml/fonts/Ubuntu-*.ttf $out/fonts/
                # Match build.sh: the server serves precompressed assets on
                # mobile, while rewriting index.html and kog_web.js itself.
                find "$out" -type f ! -name '*.gz' ! -name 'index.html' ! -name 'kog_web.js' -exec sh -c \
                  'gzip -9 -c "$1" > "$1.gz"' _ {} \;
              '';
            };
            # One compile for dev and the system: this builds in the target
            # directory scripts/dev.sh uses, so it reuses what the dev loop
            # compiled. Falls back to a throwaway directory when the sandbox
            # doesn't expose the cache.
            compiled = pkgs.rustPlatform.buildRustPackage {
              pname = "kog";
              version = (builtins.fromTOML (builtins.readFile ./Cargo.toml)).package.version;
              src = ./.;
              inherit cargoDeps;
              nativeBuildInputs = [
                pkgs.cmake
                pkgs.ninja
                pkgs.pkg-config
                pkgs.clang
                pkgs.mold
                pkgs.rsync
                pkgs.flock
                pkgs.makeWrapper
                pkgs.qt6.wrapQtAppsHook
              ];
              buildInputs = kogLibraries;
              inherit KOG_CARGO_VENDOR KOG_PKG_CONFIG_PATH LIBCLANG_PATH;
              QMAKE = "${qtEnv}/bin/qmake";
              # Cargo invokes CMake/Ninja for decoder libraries; they must not
              # replace Cargo's top-level configure/build/install phases.
              dontUseCmakeConfigure = true;
              dontUseNinjaBuild = true;
              dontUseNinjaCheck = true;
              dontUseNinjaInstall = true;
              dontConfigure = true;
              # Rewriting native/**/config.guess would mark native/ as changed.
              dontUpdateAutotoolsGnuConfigScripts = true;
              preBuild = ''
                export PATH="${qtEnv}/bin:${qtEnv}/libexec:$PATH"
                # Qt's setup hook can replace QMAKE with qtbase's split output.
                # CXX-Qt needs the combined installation's QML .prl metadata.
                export QMAKE="${qtEnv}/bin/qmake"
                export QT_INCLUDE_PATH="${qtEnv}/include"
                export QT_LIBEXEC_PATH="${qtEnv}/libexec"
                # The crate falls back to a committed placeholder page.
                rm -rf crates/kog-server/web
                mkdir -p crates/kog-server/web
                cp -r ${kogWeb}/. crates/kog-server/web/
                chmod -R u+w crates/kog-server/web
                # Vendored crates, mold, and the same compilers and pkg-config
                # path as the dev shell.
                export PKG_CONFIG_PATH="$(<"$KOG_PKG_CONFIG_PATH")"
                export PKG_CONFIG_PATH_x86_64_unknown_linux_gnu="$PKG_CONFIG_PATH"
                export CC=gcc CXX=g++ AR=ar
                unset CFLAGS CXXFLAGS LDFLAGS ARFLAGS PKG_CONFIG_LIBDIR KOG_QML_DIR
                # The dev profile is release-grade (see Cargo.toml).
              '';
              doCheck = false;
              buildPhase = persistentCargo "kog" "--profile dev --workspace --bins";
              installPhase = ''
                runHook preInstall
                install -Dm755 -t "$out/bin" target/debug/kog target/debug/kog-tui target/debug/kog-server
                install -Dm644 packaging/linux/org.kog.player.desktop "$out/share/applications/org.kog.player.desktop"
                install -Dm644 qml/icons/kog.svg "$out/share/icons/hicolor/scalable/apps/org.kog.player.svg"
                install -Dm644 packaging/linux/org.kog.player.metainfo.xml "$out/share/metainfo/org.kog.player.metainfo.xml"
                runHook postInstall
              '';
            };
          in
          {
            # Exposed so the frontend can be built (and inspected) on its own:
            # release jobs build it, then the package build embeds it.
            kog-web = kogWeb;
            web = kogWeb;
            inherit compiled;
            # The headless server alone, so its closure leaves Qt out.
            kog-server = pkgs.runCommand "kog-server-${compiled.version}" { } ''
              install -Dm755 ${compiled}/bin/kog-server $out/bin/kog-server
            '';
            # The server as a Docker image for a home server:
            #   nix build .#docker && docker load < result
            # Settings, library database and covers live in /config, /data
            # and /cache (the XDG folders); mount them to keep them.
            docker = pkgs.dockerTools.buildLayeredImage {
              name = "kog-server";
              tag = "latest";
              contents = [ pkgs.cacert pkgs.dockerTools.fakeNss ];
              extraCommands = "mkdir -p tmp config data cache && chmod 1777 tmp config data cache";
              config = {
                Entrypoint = [ "${inputs.self.packages.${system}.kog-server}/bin/kog-server" ];
                ExposedPorts = { "8420/tcp" = { }; };
                Env = [
                  "XDG_CONFIG_HOME=/config"
                  "XDG_DATA_HOME=/data"
                  "XDG_CACHE_HOME=/cache"
                  "HOME=/data"
                  "SSL_CERT_FILE=${pkgs.cacert}/etc/ssl/certs/ca-bundle.crt"
                ];
              };
            };
            # The revision lives here rather than in the compiled package, so
            # a commit that doesn't change the source reuses the compile.
            # The build itself (devloop runs its steps on the working tree),
            # with the revision for its About box.
            default = compiled.overrideAttrs (old: {
              postFixup = (old.postFixup or "") + ''
                wrapProgram $out/bin/kog \
                  --set KOG_BUILD_REV "${inputs.self.shortRev or inputs.self.dirtyShortRev or "unknown"}"
              '';
              meta = {
                description = "Format-comprehensive local music player";
                homepage = "https://github.com/benwbooth/Kog";
                license = pkgs.lib.licenses.gpl3Plus;
                platforms = pkgs.lib.platforms.linux;
                mainProgram = "kog";
              };
            });
          }
        );
        apps = pkgs.lib.optionalAttrs pkgs.stdenv.hostPlatform.isLinux {
          default = { type = "app"; program = "${inputs.self.packages.${system}.default}/bin/kog"; };
        };
        devShells.default = pkgs.mkShell {
          packages =
            (with pkgs; [
              bacon
              cargo
              cargo-watch
              ccache
              clang
              clippy
              cmake
              ninja
              nodejs
              pkg-config
              lld
              mold
              rsync
              rust-analyzer
              rustc
              rustfmt
              wasm-bindgen-cli
              watchexec
              zlib
            ])
            ++ [ kogFfmpeg kogLibarchive ]
            ++ pkgs.lib.optionals pkgs.stdenv.hostPlatform.isLinux [
              pkgs.alsa-lib
              pkgs.libxcb-cursor
            ]
            ++ qtModules;

          QMAKE = "${qtEnv}/bin/qmake";
          inherit KOG_CARGO_VENDOR KOG_PKG_CONFIG_PATH LIBCLANG_PATH;
          FLAKE_INPUTS = builtins.concatStringsSep ":" (
            map (input: input.outPath) (builtins.attrValues (builtins.removeAttrs inputs [ "self" ]))
          );

          shellHook = ''
            export PATH="${qtEnv}/bin:${qtEnv}/libexec:$PATH"
            # The host environment can carry NIX_CFLAGS_LINK="-L/usr/lib",
            # and on NixOS /usr/lib holds the system's glibc, which can be
            # newer than the shell's; a binary linked against it won't load.
            # Drop those paths so links here only see the shell's glibc.
            NIX_CFLAGS_LINK="$(printf '%s\n' ''${NIX_CFLAGS_LINK:-} | grep -v '^-L/usr/lib' | tr '\n' ' ')"
            export NIX_CFLAGS_LINK
            export QMAKE="${qtEnv}/bin/qmake"
            export QT_INCLUDE_PATH="${qtEnv}/include"
            export QT_LIBEXEC_PATH="${qtEnv}/libexec"
            export QT_PLUGIN_PATH="${qtEnv}/lib/qt-6/plugins"
            export QML_IMPORT_PATH="${qtEnv}/lib/qt-6/qml"
            export LD_LIBRARY_PATH="${pkgs.lib.makeLibraryPath linuxRuntimeLibraries}:''${LD_LIBRARY_PATH:-}"
            # kog-native's C and C++ libraries through ccache: a build script
            # rerun (new output folder, changed flags) then recompiles only
            # what really changed instead of half an hour of everything.
            # It runs this shell's cc (overriding .cargo/config.toml's
            # HOST_CC), hashes the compiler wrapper's contents, and keys the
            # cache on the flags Nix adds behind the command line, so a
            # different compiler or glibc never reuses an object. Paths are
            # relative to the checkout, so a new output folder still hits.
            export HOST_CC="ccache cc" HOST_CXX="ccache c++"
            export CMAKE_C_COMPILER_LAUNCHER=ccache CMAKE_CXX_COMPILER_LAUNCHER=ccache
            export CCACHE_COMPILERCHECK=content
            export CCACHE_BASEDIR="$PWD" CCACHE_NOHASHDIR=1
            CCACHE_NAMESPACE="$(printf '%s\n' "''${NIX_CFLAGS_COMPILE:-}" "''${NIX_CFLAGS_COMPILE_FOR_BUILD:-}" | sha256sum | cut -c1-16)"
            export CCACHE_NAMESPACE
          '';
        };

        formatter = pkgs.nixfmt;
      }
    );
}
