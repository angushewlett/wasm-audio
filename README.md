This is a journey into sound.

hello-world project for wasm/audioworklet.

You will need:
- Python 3
- Emscripten SDK
- a Wasm & Audioworklet capable browser

1) install python3 & emscripten, activate emscripten
2) check out this repo & cd into it
3) compile tone.cpp to webassembly: emcc tone.cpp -Os -Wl,--no-entry -s STANDALONE_WASM=1 -s EXPORTED_FUNCTIONS='["_audio_init","_audio_render","_get_audio_buffer"]' -o tone.wasm
4) run python's local webserver to enable browser access to webassembly.html: python3 -m http.server 8000
5) https:// to localhost:8000/webassembly.html
6) you should see a web page with a button titled "Start Audio". Click it and you'll hear the sine wave produced by tone.cpp
   
