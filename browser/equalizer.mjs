// Browser DSP backend for the same 31 controls and presets as Equalizer.benui.
// Each player owns its filter chain. The native audio device belongs to the
// desktop process and is never touched by these settings.
export function equalizer(media, app, config) {
  const curves = new Map(config.curves.map(entry => [entry.name,entry.bands]));
  const flat = curves.get('Flat');
  if (flat?.length !== 31 || !config.curves.every(entry=>entry.bands.length===flat.length)) {
    throw new Error('Invalid Kog equalizer preset catalog.');
  }
  let gains = flat.slice();
  const frequencies = [20,25,31.5,40,50,63,80,100,125,160,200,250,315,400,500,630,800,1000,
    1200,1600,2000,2500,3100,4000,5000,6300,8000,10000,12000,16000,20000];
  const preamp = media.audioContext.createGain();
  const filters = frequencies.map(hz=>{
    const filter = media.audioContext.createBiquadFilter();
    filter.type = 'peaking';
    filter.frequency.value = Math.min(hz,media.audioContext.sampleRate/2);
    filter.Q.value = 1 / (2 ** (1/6) - 2 ** (-1/6));
    return filter;
  });
  media.audioSource.disconnect(media.analyser);
  let previous = preamp;
  media.audioSource.connect(preamp);
  for (const band of filters) {
    previous.connect(band);
    previous = band;
  }
  previous.connect(media.analyser);

  app.set('equalizer_preset_names',[...curves.keys()].join('\n'));
  app.set('equalizer_preset','Flat');
  app.set('equalizer_enabled',config.enabled);
  app.set('equalizer_track_genre',config.tracking);
  app.set('equalizer_preamp_db',config.preamp);
  const apply = () => {
    const active = app.get('equalizer_enabled');
    const now = media.audioContext.currentTime;
    preamp.gain.setTargetAtTime(active ? 10 ** (app.get('equalizer_preamp_db')/20) : 1, now, 0.01);
    filters.forEach((filter,index)=>filter.gain.setTargetAtTime(active ? gains[index] : 0,now,0.01));
    app.set('equalizer_revision',app.get('equalizer_revision')+1);
  };
  const preset = name => {
    if (!curves.has(name)) throw new RangeError('Unknown Kog equalizer preset.');
    gains = curves.get(name).slice();
    app.set('equalizer_preset',name);
    apply();
  };
  const preamplify = value => {
    if (!Number.isFinite(value) || value < -20 || value > 20) throw new RangeError('Equalizer gain must be between -20 and +20 dB');
    app.set('equalizer_preamp_db',value);
    app.set('equalizer_preset','Custom');
    apply();
  };
  Object.assign(app.methods,{
    equalizer_band_gain:index=>gains[index],
    update_equalizer_enabled:enabled=>{app.set('equalizer_enabled',enabled);apply();},
    update_equalizer_tracking:enabled=>app.set('equalizer_track_genre',enabled),
    update_equalizer_preamp:preamplify,
    level_equalizer_preamp:()=>{
      const highest=Math.max(...gains);
      if (highest>0) preamplify(-highest);
    },
    update_equalizer_band:(index,gain)=>{
      if (!Number.isInteger(index) || index<0 || index>=gains.length || !Number.isFinite(gain)) throw new RangeError('Invalid equalizer band or gain.');
      gains[index]=Math.min(20,Math.max(-20,gain));
      app.set('equalizer_preset','Custom');
      apply();
    },
    select_equalizer_preset:preset,
    flatten_equalizer:()=>{app.set('equalizer_preamp_db',0);preset('Flat');},
  });
  apply();
}
