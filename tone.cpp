// tone.cpp
// Compile with:
// emcc tone.cpp -Os -Wl,--no-entry -s STANDALONE_WASM=1 -s EXPORTED_FUNCTIONS='["_audio_init","_audio_render","_get_audio_buffer"]' -o tone.wasm


#include <math.h>
#include <stdint.h>
#include <stdio.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Max frames per render quantum in AudioWorklet is typically 128.
#define MAX_FRAMES   128
#define MAX_CHANNELS 2

static double g_sampleRate = 48000.0;
static double g_phase      = 0.0;
static double g_freq       = 440.0;
static double g_gain       = 0.2f;

// Interleaved buffer: [L0, R0, L1, R1, ...]
static float g_buffer[MAX_FRAMES * MAX_CHANNELS];

#ifdef __cplusplus
extern "C" {
#endif

// Called once from JS to set the sample rate (AudioWorklet's `sampleRate`)
__attribute__((used))
void audio_init(double sampleRate, double freq, double gain)
{
    g_sampleRate = sampleRate;
    g_phase      = 0.0;
    g_freq       = freq;
    g_gain       = gain;
}

// Returns pointer to the internal audio buffer in WASM memory
__attribute__((used))
float* get_audio_buffer(void)
{
    return g_buffer;
}

// Our "audio buffer callback":
// Fills g_buffer with `numFrames` frames of mono or stereo audio.
__attribute__((used))
void audio_render(int numFrames, int numChannels)
{
    if (numFrames > MAX_FRAMES) numFrames = MAX_FRAMES;
    if (numChannels < 1) numChannels = 1;
    if (numChannels > MAX_CHANNELS) numChannels = MAX_CHANNELS;

    double phaseInc = 2.0 * M_PI * g_freq / g_sampleRate;

    for (int i = 0; i < numFrames; ++i)
    {
        float s = (float)(sin(g_phase) * g_gain);  // sine
        // For a square wave instead:
        // float s = (g_phase < M_PI ? 1.0f : -1.0f) * (float)g_gain;

        for (int ch = 0; ch < numChannels; ++ch)
        {
            g_buffer[i * numChannels + ch] = s;
        }

        g_phase += phaseInc;
        if (g_phase >= 2.0 * M_PI)
            g_phase -= 2.0 * M_PI;
    }
}

#ifdef __cplusplus
}
#endif

int main()
{
	printf("Testing 123...\n");
	return 1;
}
