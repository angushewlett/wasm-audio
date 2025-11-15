class WasmToneProcessor extends AudioWorkletProcessor {
  constructor(options) {
    super();

    this.ready = false;

    const bytes = options.processorOptions.wasmBytes;
    this.freq = options.processorOptions.freq || 440.0;
    this.gain = options.processorOptions.gain || 0.2;

    this._initWasm(bytes);
  }

  async _initWasm(bytes) {
    const { instance } = await WebAssembly.instantiate(bytes, { env: {} });

    this.wasm = instance;
    const exports = instance.exports;

    this.mem = new Float32Array(exports.memory.buffer);

    this.audio_init       = exports.audio_init;
    this.audio_render     = exports.audio_render;
    this.get_audio_buffer = exports.get_audio_buffer;

    this.bufferPtr = this.get_audio_buffer();

    this.audio_init(sampleRate, this.freq, this.gain);

    this.ready = true;
  }

  process(inputs, outputs) {
    if (!this.ready) return true;

    const output = outputs[0];
    const numChannels = output.length;
    const numFrames = output[0].length;

    this.audio_render(numFrames, numChannels);

    const base = this.bufferPtr >> 2;
    const buf = this.mem.subarray(base, base + numFrames * numChannels);

    // deinterleave
    for (let ch = 0; ch < numChannels; ch++) {
      const out = output[ch];
      for (let i = 0; i < numFrames; i++) {
        out[i] = buf[i * numChannels + ch];
      }
    }

    return true;
  }
}

registerProcessor('wasm-tone-processor', WasmToneProcessor);

