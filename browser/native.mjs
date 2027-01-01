// Browser platform services for the actual Kog desktop BenUI scene. All workspace
// queries and mutations use the shared native controller service; no web views
// or separate workspace policy are maintained here.
import {BrowserMedia} from './benui/media.mjs';
import {loadPure} from './pure.mjs';
import {equalizer} from './equalizer.mjs';
import {BrowserExporter} from './export.mjs';

const json=value=>JSON.stringify(value);
export async function register(runtime,renderer,options={}) {
  const resolveImage=renderer.imageURL.bind(renderer);
  renderer.imageURL=source=>{
    if(typeof source==='string'&&source.startsWith('image://icon/kog-')){
      const name=source.slice('image://icon/'.length).split('?')[0];
      if(/^kog-[a-z0-9-]+$/.test(name))return './icons/'+name+'.svg';
    }
    return resolveImage(source);
  };
  await Promise.all([document.fonts.load('14px "Ubuntu Nerd Font Propo"'),document.fonts.load('bold 14px "Ubuntu Nerd Font Propo"')]);
  Object.assign(runtime.applicationFont,{family:'Ubuntu Nerd Font Propo'});
  Object.assign(runtime.globals.names.Qt.application,{name:'Kog',version:options.version});
  const request=async(path,method='GET',body)=>{
    const response=await fetch(path,{method,credentials:'same-origin',headers:body===undefined?{}:{'Content-Type':'application/json'},body:body===undefined?undefined:json(body)});
    const text=await response.text();let value;
    try{value=text?JSON.parse(text):null;}catch{throw new Error(`Kog ${path}: invalid JSON (${response.status})`);}
    if(!response.ok)throw new Error(value?.error||`Kog ${path}: HTTP ${response.status}`);
    return value;
  };
  const [schema,config,columns,library,session,policy,tiles]=await Promise.all([
    request('./native-schema.json'),request('/api/config'),request('/api/columns'),request('/api/tracks'),request('/api/controller/session','POST',{}),loadPure(new URL('./policy.wasm',import.meta.url)),request('/api/playlists/covers'),
  ]);
  const preloaded=await request('/api/controller/query','POST',{session:session.session,queries:['effects_state','embedding_backend','export_formats','equalizer_config'].map(method=>({id:method,method,args:[]}))});
  const metadata=new Map(preloaded.results.map(result=>{if(!result.ok)throw new Error(result.error);return [result.id,result.result];}));
  let snapshot=session,app;
  const cache=new Map();
  const sessionKey=`kog:${session.session}:`;
  const key=(method,args)=>sessionKey+json([method,args]);
  const error=err=>{app?.set('status',err.message);runtime.report(err,'Kog browser service');};
  const operation=promise=>promise.catch(error);
  const media=new BrowserMedia({onError:error});
  const audio=media.element;
  const initialize=(name,node)=>{
    node.visual=false;
    for(const [prop,type]of Object.entries(schema[name]?.types||{}))node.propertyTypes.set(prop,type);
    for(const [prop,value]of Object.entries(schema[name]?.properties||{}))node.set(prop,value);
  };
  const seed=()=>{
    if(!snapshot.tabGenerations||!snapshot.tabRows||!snapshot.workspace)throw new Error('Incomplete Kog controller snapshot');
    cache.clear();
    for(const method of ['workspace_json','workspace_json_for_selection'])cache.set(key(method,method.endsWith('selection')?[0]:[]),json(snapshot.workspace));
    cache.set(key('playlists_json',[]),json(snapshot.playlists));
    cache.set(key('workspace_current_index',[]),snapshot.properties.current_index);
    for(const [method,value]of metadata)cache.set(key(method,[]),value);
    for(const [tab,generation]of Object.entries(snapshot.tabGenerations))cache.set(key('workspace_tab_generation',[tab]),generation);
  };
  const update=data=>{
    snapshot=data;seed();
    if(app)for(const [prop,value]of Object.entries(data.properties))app.set(prop,value);
    runtime.invalidateAsync?.(sessionKey);
  };
  update(snapshot);
  const query=(method,args=[])=>{
    const cacheKey=key(method,args);
    if(cache.has(cacheKey))return cache.get(cacheKey);
    return runtime.readAsync(cacheKey,async()=>{
      const result=await request('/api/controller/query','POST',{session:session.session,queries:[{id:cacheKey,method,args}]});
      const response=result.results[0];if(!response.ok)throw new Error(response.error);
      cache.set(cacheKey,response.result);return response.result;
    });
  };
  const command=async(method,args=[])=>{
    const data=await request('/api/controller/command','POST',{session:session.session,method,args});update(data);return data;
  };
  const rowValue=(tab,row,column)=>snapshot.tabRows?.[tab]?.[Number(row)]?.[column]??'';
  const playlistIcons=new Map(tiles.playlists.map(entry=>[String(entry.id),entry.covers[0]?.image]));
  const artwork=(tab,row)=>{
    const track=snapshot.tabRows[tab]?.[row];
    if(!track?.disk||track.missing)return '';
    return runtime.readAsync(key('artwork',[track.path,track.artist,track.album]),async()=>{
      const params=new URLSearchParams({path:track.disk,entry:track.entry,artist:track.artist,album:track.album,kind:track.entry?'archive':'file',size:'96'});
      const result=await request('/api/art/thumb?'+params);
      return result.image?'/api/art/thumbs/'+encodeURIComponent(result.image):'';
    });
  };
  const exporter=new BrowserExporter({track:row=>snapshot.tabRows?.queue?.[row],url:path=>`/api/stream?path=${encodeURIComponent(path)}`,onChange:state=>{app?.set('status',state.message);}});
  const currentPath=()=>rowValue('queue',snapshot.visible.indexOf(snapshot.properties.current_index),'path');
  const play=async(method,args)=>{
    await command(method,args);const path=currentPath();
    if(!path)throw new Error('The selected Kog track has no playable path.');
    await media.load(`/api/stream?browser=1&path=${encodeURIComponent(path)}`,{autoplay:true});
    app.set('status','Playing');
  };
  const reflectAudio=()=>{
    if(!app)return;
    const status=media.status();
    const state=!media.active||audio.ended?'stopped':audio.paused?'paused':'playing';
    app.set('playback_state',state);app.set('position_seconds',status.time);app.set('duration_seconds',status.duration);app.set('volume',audio.volume);
  };
  let polling;
  const poll=()=>{
    if(polling)return polling;
    polling=operation(request('/api/controller/snapshot','POST',{session:session.session,revision:snapshot.revision}).then(data=>{
      if(data.revision!==snapshot.revision)update(data);
    }).finally(()=>{polling=null;}));return polling;
  };
  runtime.registerNative('AppController',node=>{
    initialize('AppController',node);app=node;
    for(const [prop,value]of Object.entries(snapshot.properties))node.set(prop,value);
    node.set('playlist_column_layout',columns.layout||'');
    node.set('service_capabilities',json({nativeSynths:false,coverArtPolling:false,desktopArtwork:false,radioPolling:false,exportFolder:false,exportEffects:false,metadataHints:false}));
    media.enableLevels(true);
    equalizer(media,node,metadata.get('equalizer_config'));
    node.set('playback_state','stopped');
    node.set('radio_active',false);
    node.set('show_tray_icon',false);node.set('close_to_tray',false);
    Object.assign(node.methods,{
      load_ui_setting:(name,fallback)=>localStorage.getItem(`kog.ui.${name}`)??fallback,
      save_ui_setting:(name,value)=>{localStorage.setItem(`kog.ui.${name}`,value);return true;},
      workspace_json:()=>query('workspace_json'),workspace_json_for_selection:count=>json(count>0?snapshot.workspaceSelected:snapshot.workspace),
      effects_state:()=>query('effects_state'),embedding_backend:()=>query('embedding_backend'),export_formats:()=>json(JSON.parse(query('export_formats')).filter(format=>format.id==='wav')),
      start_export:(rows,settings)=>exporter.start(rows,settings),export_state:()=>json(exporter.state),cancel_export:()=>exporter.cancel(),
      album_groups:()=>query('album_groups'),workspace_tab_album_groups:(tab,rows)=>query('workspace_tab_album_groups',[tab,rows]),workspace_tab_tags_pending:tab=>query('workspace_tab_tags_pending',[tab]),
      queue_selection_state:rows=>{app.get('playlist_revision');return policy.membership(rows,snapshot.visible,snapshot.queueMarks);},
      stop_after_selection_state:rows=>{app.get('playlist_revision');return policy.membership(rows,snapshot.visible,snapshot.stopMarks);},
      toggle_queue:rows=>operation(command('toggle_queue',[rows])),
      toggle_stop_after:rows=>operation(command('toggle_stop_after',[rows])),
      clear_queue:()=>operation(command('clear_queue')),
      playlists_json:()=>query('playlists_json'),selection_json:policy.selection,shown_total_time:()=>query('shown_total_time'),
      workspace_current_index:()=>query('workspace_current_index'),workspace_tab_generation:tab=>query('workspace_tab_generation',[tab]),
      playlist_icon:id=>{
        const image=playlistIcons.get(String(id));
        return image?'/api/playlist-covers/'+encodeURIComponent(image):'';
      },
      track_missing_at:row=>snapshot.tabRows.queue[row]?.missing===true,
      track_status_message_at:row=>rowValue('queue',row,'status_'+app.get('playback_state')),
      track_cover_at:row=>artwork('queue',row),
      workspace_tab_cover_at:artwork,
      track_value_at:(row,column)=>rowValue('queue',row,column),
      workspace_track_value_at:(row,column)=>rowValue(snapshot.workspace.active,row,column),
      workspace_tab_value_at:(tab,row,column)=>rowValue(tab,row,column),
      workspace_command:raw=>operation(command('workspace_command',[raw])),
      open_playlist_tab:id=>operation(command('open_playlist_tab',[id])),load_playlist_into_pane:id=>operation(command('load_playlist_into_pane',[id])),
      filter_playlist:text=>operation(command('filter_playlist',[text])),
      play_index:index=>operation(play('play_index',[index])),activate_playlist_index:index=>operation(play('activate_playlist_index',[index])),
      play_pause:()=>{if(audio.currentSrc){if(audio.paused)operation(media.play());else media.pause();}else operation(play('play_index',[Math.max(0,snapshot.visible.indexOf(snapshot.properties.current_index))]));},
      previous:()=>operation(play('play_index',[Math.max(0,snapshot.visible.indexOf(snapshot.properties.current_index)-1)])),
      next:()=>operation(play('play_index',[Math.min(snapshot.visible.length-1,snapshot.visible.indexOf(snapshot.properties.current_index)+1)])),
      stop:()=>{media.stop();reflectAudio();},seek:seconds=>media.seek(Number(seconds)),set_volume_level:volume=>{media.setVolume(Number(volume));reflectAudio();},
      poll_playback:reflectAudio,poll_workspace:poll,poll_library_changes:poll,
      poll_audio_levels:()=>{const bands=media.levels();['low','low_mid','mid','high_mid','high','air'].forEach((band,index)=>node.set(`audio_level_${band}`,bands[index]));},
      server_settings_json:()=>json({...config,status:{running:true,url:location.origin}}),server_addresses_json:()=>json([location.origin]),
      save_playlist_column_layout:layout=>operation(request('/api/columns','POST',{layout}).then(()=>node.set('playlist_column_layout',layout))),
      build_revision:()=>options.buildRevision,build_timestamp:()=>options.builtAt,
    });
    for(const column of ['title','artist','album','length','genre','number','metadata_number','status'])node.methods[`track_${column}_at`]=row=>rowValue('queue',row,column==='number'||column==='metadata_number'?'index':column);
    for(const event of ['play','pause','timeupdate','loadedmetadata','volumechange','ended'])audio.addEventListener(event,reflectAudio);
    node.disposers.push(()=>{media.dispose();exporter.dispose();});
    const close=()=>{void fetch('/api/controller/session',{method:'DELETE',credentials:'same-origin',headers:{'Content-Type':'application/json'},body:json({session:session.session}),keepalive:true});};
    globalThis.addEventListener('pagehide',close,{once:true});node.disposers.push(()=>{globalThis.removeEventListener('pagehide',close);close();});
  });
  runtime.registerNative('FileTreeModel',node=>{
    initialize('FileTreeModel',node);
    let rows=[];let generation=0;
    const byPath=new Map();
    const trackIcons=new Map(snapshot.tabRows.queue.map(track=>[track.disk,track.format_icon]));
    const modelRow=entry=>{
      const directory=!!entry.is_dir;
      const trackIcon=trackIcons.get(entry.path);
      const row={...entry,modelIndex:entry.path,fileName:entry.name,filePath:entry.path,
        fileIcon:directory?'folder':trackIcon||'audio-x-generic',hasChildren:directory};
      byPath.set(entry.path,row);
      return row;
    };
    const directoryRows=data=>[
      ...data.directories.map(entry=>modelRow({...entry,is_dir:true})),
      ...data.files.map(entry=>modelRow({...entry,is_dir:false})),
    ];
    const changed=()=>{
      node.rows=rows;
      node.modelRevision=(node.modelRevision||0)+1;
      node.set('@rows',rows);
      node.set('count',rows.length);
      runtime.invalidate();
    };
    node.loadChildren=async path=>{
      const current=generation,folder=byPath.get(path);
      if(!folder?.is_dir)throw new Error('The selected Kog folder no longer exists.');
      const data=await request('/api/library?path='+encodeURIComponent(path));
      if(current!==generation||folder!==byPath.get(path))return;
      folder.children=directoryRows(data);
      changed();
    };
    const load=async path=>{
      const current=++generation;node.set('searching',true);
      try{const data=await request(`/api/library?path=${encodeURIComponent(path||library.musicDir||'')}`);if(current!==generation)return;
        byPath.clear();
        rows=directoryRows(data);
        changed();
        node.set('root_path',data.path);node.set('parent_path',data.parent||'');node.set('can_go_up',!!data.parent&&data.path!==library.musicDir);node.set('viewRootIndex',-1);node.set('searchStatus','');
      }catch(err){node.set('searchStatus',err.message);error(err);}finally{node.set('searching',false);}
    };

    const pathFor=index=>typeof index==='string'?index:rows[Number(index)]?.path||'';
    Object.assign(node.methods,{
      highlightedName:(source,search,elided,whole)=>query('highlighted_name',[source,search,elided,whole]),
      set_root_path_text:path=>operation(load(path)),set_root_url:path=>operation(load(String(path).replace(/^file:\/\//,''))),setRootPath:path=>operation(load(path)),refresh_tree:()=>operation(load(node.get('root_path'))),
      file_url:index=>`/api/stream?path=${encodeURIComponent(pathFor(index))}`,path_url:path=>`/api/stream?path=${encodeURIComponent(path)}`,
      is_directory:index=>byPath.get(pathFor(index))?.is_dir===true,is_path_directory:path=>rows.some(r=>r.path===path&&r.is_dir)||path===node.get('root_path'),
      path_for_index:pathFor,display_name:path=>String(path).split('/').filter(Boolean).at(-1)||'/',icon_name:index=>byPath.get(pathFor(index))?.fileIcon,loadedIndex:path=>byPath.has(path)?path:-1,rowCount:()=>rows.length,
    });
    let searchTimer;
    node.event('searchTextChanged').connect(query=>{
      clearTimeout(searchTimer);
      searchTimer=setTimeout(()=>operation((async()=>{
        if(!String(query||'').trim()){await load(node.get('root_path'));return;}
        const current=++generation;node.set('searching',true);
        try{const data=await request(`/api/library/search?q=${encodeURIComponent(query)}&root=${encodeURIComponent(node.get('root_path'))}`);if(current!==generation)return;
          byPath.clear();rows=data.results.map(modelRow);changed();node.set('searchStatus',data.limited?'Search results were limited. Narrow the search.':'');
        }catch(err){node.set('searchStatus',err.message);throw err;}finally{node.set('searching',false);}
      })()),150);
    });
    node.disposers.push(()=>clearTimeout(searchTimer));
    node.set('root_path',library.musicDir||'');
    operation(load(library.musicDir));
  });
  // The exact desktop palette defaults are exported from bridge.ben, rather
  // than restyled by a web stylesheet.
  for(const name of ['Palette','SystemPalette'])runtime.registerNative(name,node=>initialize('Palette',node));
  runtime.registerNative('IconTheme',node=>{node.visual=false;node.event('darkChanged').connect(dark=>document.documentElement.style.colorScheme=dark?'dark':'light');});
  runtime.registerNative('SkinLibrary',node=>{initialize('SkinLibrary',node);node.set('status','This Kog server does not expose native skin management.');});
  runtime.registerNative('ModernSkinProfile',node=>initialize('ModernSkinProfile',node));
  runtime.registerNative('WebChannel',node=>initialize('WebChannel',node));
  runtime.registerNative('SystemTrayIcon',node=>{node.visual=false;node.values.set('available',false);});
}
